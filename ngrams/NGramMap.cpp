//
// Created by Kai Wen Li on 9/22/25.
//

#include "NGramMap.h"
#include "../rapidcsv.h"
#include <string>
#include <map>
#include <vector>
#include <iostream>

#include <fstream>
#include <ranges>
#include <sstream>
#include <utility>
#include <utility>


namespace {
    std::vector<std::string> ssplit(const std::string& s, const std::string& delimiter) {
        std::string ss = s;
        std::vector<std::string> tokens;
        size_t pos = 0;
        std::string token;

        while ((pos = ss.find(delimiter)) != std::string::npos) {
            token = ss.substr(0, pos);
            tokens.push_back(token);
            ss.erase(0, pos + delimiter.length());
        }
        tokens.push_back(token); // add final token

        return tokens;
    }
}

NGramMap::NGramMap() = default;

NGramMap::NGramMap(const std::string& wordsfile, const std::string& countsfile) {

    std::cout << "Opening: " << wordsfile << std::endl;
    // Parse the words file
    parse_words(wordsfile);
    parse_counts(countsfile);
}

TimeSeries NGramMap::countHistory(const std::string& word, int startYear, int endYear) {
    TimeSeries ts;
    if (!MAP.contains(word)) return ts;
    ts = getTS(word);
    TimeSeries bounded_ts(ts, startYear, endYear);
    return bounded_ts;
}

TimeSeries NGramMap::countHistory(const std::string& word) {
    TimeSeries ts;
    if (!MAP.contains(word)) return ts;
    ts = getTS(word);
    return ts;
}

TimeSeries NGramMap::totalCountHistory() {
    TimeSeries ts;
    for (const auto&[fst, snd] : COUNTS) {
        ts.insertYear(fst, snd);
    }
    return ts;
}

TimeSeries NGramMap::weightHistory(const std::string& word, const int startYear, const int endYear) {
    TimeSeries ts;
    const TimeSeries ts2 = totalCountHistory();
    if (!MAP.contains(word)) {
        return ts;
    } else {
        ts = countHistory(word, startYear, endYear);
        const TimeSeries bounded_ts2(ts2, startYear, endYear);
        return ts.dividedBy(bounded_ts2);
    }
}

TimeSeries NGramMap::weightHistory(std::string word) {
    TimeSeries ts;
    const TimeSeries ts2 = totalCountHistory();
    if (!MAP.contains(word)) {
        return ts;
    } else {
        ts = countHistory(word);
        return ts.dividedBy(ts2);
    }
}

TimeSeries NGramMap::summedWeightHistory(std::vector<std::string> words, int startYear, int endYear) {
    TimeSeries sum;
    for (const auto& word : words) {
        TimeSeries ts = countHistory(word, startYear, endYear);
        if (ts.empty()) continue;

        if (sum.empty()) sum = countHistory(word, startYear, endYear);
        else sum = sum.plus(ts);
    }
    const TimeSeries total(totalCountHistory(), startYear, endYear);
    return sum.dividedBy(total);
}

TimeSeries NGramMap::summedWeightHistory(std::vector<std::string> words) {
    TimeSeries sum;
    for (const auto& word : words) {
        TimeSeries ts = countHistory(word);
        if (ts.empty()) continue;

        if (sum.empty()) sum = countHistory(word);
        else sum = sum.plus(ts);
    }

    const TimeSeries total = totalCountHistory();
    return sum.dividedBy(total);
}

bool NGramMap::containsWord(const std::string& word) {
    return MAP.contains(word);
}

TimeSeries NGramMap::getTS(const std::string& word) {
    return MAP.at(word);
}

void NGramMap::insertTS(const std::string& word, TimeSeries ts) {
    MAP.insert_or_assign(word, ts);
}

void NGramMap::insertYear(int year, double totalCount) {
    COUNTS.insert(std::pair<int, double>(year, totalCount));
}

void NGramMap::print_words() {
    std::vector<std::string> words;
    for (const auto &key: MAP | std::views::keys) {
        words.push_back(key);
    }

    for (const auto & word : words) {
        std::cout << word << std::endl;
    }
}

std::vector<std::string> NGramMap::get_words() {
    std::vector<std::string> words;
    for (const auto &key: MAP | std::views::keys) {
        words.push_back(key);
    }
    return words;
}

void NGramMap::parse_words(const std::string& wordsfile) {
    rapidcsv::Document doc(wordsfile, rapidcsv::LabelParams(-1, -1),
        rapidcsv::SeparatorParams('\t'));

    std::vector<std::string> words = doc.GetColumn<std::string>(0);
    std::vector<int> year = doc.GetColumn<int>(1);
    std::vector<double> app = doc.GetColumn<double>(2);

    for (int i = 0; i < words.size(); i++) {
        std::string word = words[i];
        int y = year[i];
        double a = app[i];
        std::cout << word << " " << y << " " << a << std::endl;
        if (containsWord(word)) {
            TimeSeries ts = getTS(word);
            ts.insertYear(y, a);
            insertTS(word, ts);
        } else {
            TimeSeries ts;
            ts.insertYear(y, a);
            insertTS(word, ts);
        }
    }
}

void NGramMap::parse_counts(const std::string& countsfile) {
    rapidcsv::Document doc(countsfile, rapidcsv::LabelParams(-1, -1),
        rapidcsv::SeparatorParams(','));

    std::vector<int> year = doc.GetColumn<int>(0);
    std::vector<double> total = doc.GetColumn<double>(1);

    for (int i = 0; i < year.size(); i++) {
        int y = year[i];
        double a = total[i];
        insertYear(y, a);
    }

    // std::ifstream infile(countsfile, std::ios::in);
    // if (!infile) {
    //     std::cerr << "file doesn't even exist bruh" << std::endl;
    //     return;
    // }
    //
    // if (!infile.is_open()) {
    //     std::cerr << "something went wrong." << std::endl;
    //     return;
    // } else {
    //     std::string line;
    //     while (getline(infile, line)) {
    //         std::istringstream iss(line);
    //         std::vector<std::string> tokens = ssplit(line, ",");
    //         int year = std::stoi(tokens[0]);
    //         double total = std::stod(tokens[1]);
    //         insertYear(year, total);
    //     }
    // }
    // infile.close();
}