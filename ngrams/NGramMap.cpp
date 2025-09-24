//
// Created by Kai Wen Li on 9/22/25.
//

#include "NGramMap.h"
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

    print_words();

    // Parse counts file
    // while (!infile.eof()) {
    //     std::string line;
    //     std::getline(infile, line);
    //     std::vector<std::string> tokens = ssplit(line, ",");
    //     int year = std::stoi(tokens[0]);
    //     double totalAppearances = std::stod(tokens[1]);
    //
    //     if (!COUNTS.contains(year)) {
    //     }
    // }
    // infile.close();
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
    return MAP[word];
}

void NGramMap::insertTS(const std::string& word, TimeSeries ts) {
    std::pair<std::string, TimeSeries> pair = std::make_pair(word, ts);
    MAP.insert(pair);
}

void NGramMap::insertYear(int year, double totalCount) {
    std::pair<int, double> pair = std::make_pair(year, totalCount);
    COUNTS.insert(pair);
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
    const std::string WORDS_FILE = "/Users/kaiwenli/Documents/projects/skeleton-sp24/data/ngrams/words_that_start_with_q.csv";

    std::ifstream infile(wordsfile, std::ios::in);
    if (!infile) {
        std::cerr << "file doesn't even exist bruh" << std::endl;
        return;
    }

    if (!infile.is_open()) {
        std::cerr << "something went wrong." << std::endl;
        return;
    } else {
        std::string line;
        while (getline(infile, line)) {
            std::istringstream iss(line);
            std::vector<std::string> tokens = ssplit(line, "\t");
            const std::string& word = tokens[0];
            int year = std::stoi(tokens[1]);
            double appearances = std::stod(tokens[2]);

            if (containsWord(word)) {
                const std::pair<int, double> p = {year, appearances};
                TimeSeries ts = getTS(word);
                ts.insertYear(year, appearances);
            } else {
                const std::pair<int, double> p = {year, appearances};
                TimeSeries ts;
                ts.insertYear(year, appearances);
                insertTS(word, ts);
            }
        }
    }
    infile.close();
}