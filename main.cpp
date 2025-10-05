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

    const std::string WORDS_FILE = "/Users/kaiwenli/Documents/projects/skeleton-sp24/data/ngrams/words_that_start_with_q.csv";
    const std::string TOTAL_COUNTS_FILE = "/Users/kaiwenli/Documents/projects/skeleton-sp24/data/ngrams/total_counts.csv";
    NGramMap ngm(WORDS_FILE, TOTAL_COUNTS_FILE);

    TimeSeries request2005to2008 = ngm.countHistory("quantity");

    std::cout << request2005to2008.toString() << std::endl;

    //define your endpoint at the root directory
    CROW_ROUTE(app, "/")([res](){
        return res;
    });

    //set the port, set the app to run on multiple threads, and run the app
    app.port(4567).multithreaded().run();
}
