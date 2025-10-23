cmake_minimum_required(VERSION 3.10)
project(a6_7_Eduard_Alaci)

set(CMAKE_CXX_STANDARD 14)

include_directories(${CMAKE_SOURCE_DIR})

# ✅ Main app executable (no Tests.cpp!)
add_executable(a6_7_Eduard_Alaci
        main.cpp
        Movie.cpp
        Repository.cpp
        Service.cpp
        UI.cpp
        Validator.cpp
        WatchList.cpp
        CSVWatchList.cpp
        HTMLWatchList.cpp
)

# ✅ Separate Tests executable
add_executable(Tests
        Tests.cpp
        Movie.cpp
        Repository.cpp
        Validator.cpp
)
