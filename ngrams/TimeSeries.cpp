//
// Created by Kai Wen Li on 9/22/25.
//

#include "TimeSeries.h"
#include <vector>
#include <algorithm>
#include <iostream>
#include <string>
#include <sstream>

TimeSeries::TimeSeries() : MIN_YEAR(1400), MAX_YEAR(2100) {
}

TimeSeries::TimeSeries(TimeSeries ts, int startYear, int endYear) {
    if (startYear > endYear) {
        throw std::invalid_argument("startYear must be greater than endYear");
    }
    for (int year: ts.keySet()) {
        if (startYear <= year && year <= endYear) {
            double value = ts.getValue(year);
            insertYear(year, value);
        }
    }
}

std::vector<int> TimeSeries::years() {
    std::vector<int> years;
    for (int year: keySet()) {
        years.push_back(year);
    }
    return years;
}

std::vector<double> TimeSeries::data() {
    std::vector<double> data;
    for (double datum : valueSet()) {
        data.push_back(datum);
    }
    return data;
}

TimeSeries TimeSeries::plus(TimeSeries ts) {
    TimeSeries sum;
    if (years().empty() && ts.years().empty()) {
        return sum;
    }

    int startYear = std::min(firstKey(), ts.firstKey());
    int endYear = std::max(lastKey(), ts.lastKey());

    for (int i = startYear; i <= endYear; i++) {
        if (!contains(i)) {
            if (ts.contains(i)) sum.insertYear(i, ts.getValue(i));
            else continue;
        }
        else {
            if (!ts.contains(i)) sum.insertYear(i, ts.getValue(i));
            else sum.insertYear(i, getValue(i) + ts.getValue(i));
        }
    }
    return sum;
}

TimeSeries TimeSeries::dividedBy(TimeSeries ts) {
    TimeSeries quotient;
    if (years().empty() && ts.years().empty()) {
        return quotient;
    }

    int startYear = std::min(MIN_YEAR, ts.MIN_YEAR);
    int endYear = std::max(MAX_YEAR, ts.MAX_YEAR);

    for (int i = startYear; i <= endYear; i++) {
        if (!contains(i)) {
            if (ts.contains(i)) continue;
        }
        else {
            if (!ts.contains(i)) throw std::invalid_argument("TimeSeries::dividedBy: key does not exist");
            else quotient.insertYear(i, getValue(i) / ts.getValue(i));
        }
    }

    return quotient;
}

void TimeSeries::insertYear(int key, double value) {
    TS.insert_or_assign(key, value);
}

std::vector<int> TimeSeries::keySet() {
    std::vector<int> keys;
    keys.reserve(TS.size());
    for (const auto& pair : TS) {
        keys.push_back(pair.first);
    }
    return keys;
}

std::vector<double> TimeSeries::valueSet() {
    std::vector<double> vals;
    vals.reserve(TS.size());
    for (const auto& pair : TS) {
        vals.push_back(pair.second);
    }
    return vals;
}

double TimeSeries::getValue(int key) {
    return TS[key];
}

int TimeSeries::firstKey() {
    std::vector<int> keys = keySet();
    return keys.front();
}

int TimeSeries::lastKey() {
    std::vector<int> keys = keySet();
    return keys.back();

}

bool TimeSeries::contains(const int year) const {
    return TS.contains(year);
}

bool TimeSeries::empty() const {
    return TS.empty();
}

std::string TimeSeries::toString() const {
    std::stringstream ss;
    ss << "{";
    bool first = true;
    for (const auto&[y, ap] : TS) {
        if (!first) ss << ", ";
        ss << "\"" << y << "\": " << ap;
        first = false;
    }
    ss << "}";
    return ss.str();
}
