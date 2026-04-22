cmake_minimum_required(VERSION 3.20)
project(AGENT-breakthrough)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

if(NOT CMAKE_BUILD_TYPE)
    set(CMAKE_BUILD_TYPE Release)
endif()

set(CMAKE_CXX_FLAGS_RELEASE "-O3 -DNDEBUG")
set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} \
    -march=native \
    -mtune=native \
    -funroll-loops \
    -ffast-math \
    -finline-functions \
    -fprefetch-loop-arrays \
    -fomit-frame-pointer \
")

add_executable(AGENT-breakthrough main.cpp
        Board.cpp
        Board.h
        Parser.cpp
        Parser.h
        Utils.h
        Game.cpp
        Game.h
        Heuristic.h
        heuristics/BalancedHeuristic.cpp
        heuristics/BalancedHeuristic.h
        heuristics/DefensiveHeuristic.cpp
        heuristics/DefensiveHeuristic.h
        heuristics/OffensiveHeuristic.cpp
        heuristics/OffensiveHeuristic.h
        Strategy.h
        strategies/NormalStrategy.cpp
        strategies/NormalStrategy.h
        strategies/NormalStrategy.cpp
        strategies/NormalStrategy.cpp
)
add_executable(AGENT-run run.cpp)
target_include_directories(AGENT-breakthrough PRIVATE include/)


target_link_options(AGENT-breakthrough PRIVATE
        -static-libgcc
        -static-libstdc++
        -static
)

target_link_options(AGENT-run PRIVATE
        -static-libgcc
        -static-libstdc++
        -static
)