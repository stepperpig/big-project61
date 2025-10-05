//
// Created by Kai Wen Li on 9/22/25.
//

#ifndef BIG_PROJECT61_NGRAMMAP_H
#define BIG_PROJECT61_NGRAMMAP_H

#include <map>
#include "TimeSeries.h"
#include <string>
#include <vector>

class NGramMap {
private:
    std::map<std::string, TimeSeries> MAP;
    std::map<int, double> COUNTS;

public:
    NGramMap(const std::string& wordsfile, const std::string& countsfile);

    NGramMap();

    TimeSeries countHistory(const std::string& word, int startYear, int endYear);

    TimeSeries countHistory(const std::string& word);

    TimeSeries totalCountHistory();

    TimeSeries weightHistory(const std::string& word, int startYear, int endYear);

    TimeSeries weightHistory(std::string word);

    TimeSeries summedWeightHistory(std::vector<std::string> words, int startYear, int endYear);

    TimeSeries summedWeightHistory(std::vector<std::string> words);

    bool containsWord(const std::string & word);

    // we'll need to abstract these calls under a unified
    // Map class that wraps over the std::map. in our current
    // state we have to overload these methods again and again...
    TimeSeries getTS(const std::string & word);

    void insertTS(const std::string & word, TimeSeries ts);

    void insertYear(int year, double totalCount);

    void print_words();

    std::vector<std::string> get_words();

    void parse_words(const std::string& wordsfile);

    void parse_counts(const std::string &countsfile);
};

#endif //BIG_PROJECT61_NGRAMMAP_H