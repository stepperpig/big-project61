//
// Created by Kai Wen Li on 9/22/25.
//

#ifndef BIG_PROJECT61_TIMESERIES_H
#define BIG_PROJECT61_TIMESERIES_H

#include <map>
#include <vector>
#include <utility>

class TimeSeries {
private:
    std::map<int, double> TS;
public:
    int MIN_YEAR;
    int MAX_YEAR;

    TimeSeries();

    TimeSeries(TimeSeries ts, int startYear, int endYear);

    std::vector<int> years();

    std::vector<double> data();

    TimeSeries plus(TimeSeries ts);

    TimeSeries dividedBy(TimeSeries ts);

    std::vector<int> keySet();

    std::vector<double> valueSet();

    int firstKey();

    int lastKey();

    double getValue(int key);

    void insertYear(int year, double value);

    bool contains(int year) const;

    bool empty() const;

    std::string toString() const;
};


#endif //BIG_PROJECT61_TIMESERIES_H