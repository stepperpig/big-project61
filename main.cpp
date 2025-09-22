#include "crow_all.h"
#include "ngrams/NGramMap.h"

int main()
{
    // crow::SimpleApp app; //define your crow application
    //
    // //define your endpoint at the root directory
    // CROW_ROUTE(app, "/")([](){
    //     return "Hello world";
    // });
    //
    // //set the port, set the app to run on multiple threads, and run the app
    // app.port(18080).multithreaded().run();
    const std::string WORDS_FILE = "/Users/kaiwenli/Documents/projects/skeleton-sp24/data/ngrams/words_that_start_with_q.csv";
    const std::string TOTAL_COUNTS_FILE = "/Users/kaiwenli/Documents/projects/skeleton-sp24/data/ngrams/total_counts.csv";
    NGramMap ngm(WORDS_FILE, TOTAL_COUNTS_FILE);


}
