#include "crow_all.h"
#include "ngrams/NGramMap.h"
#include "ngrams/TimeSeries.h"
#include <string>
#include <vector>
#include <map>
#include <iostream>
#include <utility>

int main()
{
    std::string res;

    crow::SimpleApp app; //define your crow application

    const std::string WORDS_FILE = "/Users/kaiwenli/Documents/projects/skeleton-sp24/data/ngrams/very_short.csv";
    const std::string TOTAL_COUNTS_FILE = "/Users/kaiwenli/Documents/projects/skeleton-sp24/data/ngrams/total_counts.csv";
    NGramMap ngm(WORDS_FILE, TOTAL_COUNTS_FILE);

    TimeSeries request2005to2008 = ngm.countHistory("request");

    std::cout << request2005to2008.toString() << std::endl;

    std::vector<int> expectedYears = {2005, 2006, 2007, 2008};
    std::vector<double> expectedCounts = {646179.0, 677820.0, 697645.0, 795265.0};

    std::cout << request2005to2008.years().size() << std::endl;

    // //define your endpoint at the root directory
    // CROW_ROUTE(app, "/")([res](){
    //     return res;
    // });
    //
    // //set the port, set the app to run on multiple threads, and run the app
    // app.port(4567).multithreaded().run();

}
