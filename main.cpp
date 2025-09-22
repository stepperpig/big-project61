#include "crow_all.h"
#include "ngrams/NGramMap.h"
#include "ngrams/TimeSeries.h"
#include <string>
#include <vector>
#include <map>
#include <utility>

int main()
{
    std::string res;

    crow::SimpleApp app; //define your crow application

    const std::string WORDS_FILE = "/Users/kaiwenli/Documents/projects/skeleton-sp24/data/ngrams/words_that_start_with_q.csv";
    const std::string TOTAL_COUNTS_FILE = "/Users/kaiwenli/Documents/projects/skeleton-sp24/data/ngrams/total_counts.csv";
    NGramMap ngm(WORDS_FILE, TOTAL_COUNTS_FILE);

    std::vector<std::string> words = ngm.get_words();
    std::map<std::string, TimeSeries> histories;

    for (std::string w : words) {
        TimeSeries ts = ngm.countHistory(w, 1860, 1950);
        std::pair<std::string, TimeSeries> pair = std::make_pair(w, ts);
        histories.insert(pair);
    }

    for (const auto& pair : histories) {
        TimeSeries ts = pair.second;
        res += pair.first + ": ";
        res += ts.toString();
        res += "\n";
    }

    //define your endpoint at the root directory
    CROW_ROUTE(app, "/")([res](){
        return res.c_str();
    });

    //set the port, set the app to run on multiple threads, and run the app
    app.port(4567).multithreaded().run();

}
