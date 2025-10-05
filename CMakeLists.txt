cmake_minimum_required(VERSION 4.0)
project(big_project61)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_BUILD_TYPE Debug)

set(ASIO_INCLUDE_DIR "/opt/homebrew/Cellar/asio/1.36.0/include")
add_subdirectory(csv-parser)

add_executable(big_project61 main.cpp
        ngrams/TimeSeries.cpp
        ngrams/NGramMap.cpp
        ngrams/NGramMap.h
        ngrams/TimeSeries.h
)

target_include_directories(big_project61 PUBLIC
        "/opt/homebrew/Cellar/asio/1.36.0/include"
)

target_link_libraries(big_project61 csv)