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

# Wspólna logika jako biblioteka statyczna
add_library(common STATIC
        Board.cpp
        Parser.cpp
        Game.cpp
        heuristics/BalancedHeuristic.cpp
        heuristics/DefensiveHeuristic.cpp
        heuristics/OffensiveHeuristic.cpp
        strategies/NormalStrategy.cpp
)
target_include_directories(common PUBLIC include/)

add_executable(AGENT-breakthrough main.cpp)
target_link_libraries(AGENT-breakthrough PRIVATE common)

add_executable(AGENT-mediator mediator.cpp)
target_link_libraries(AGENT-mediator PRIVATE common)

foreach(TARGET AGENT-breakthrough AGENT-mediator)
    target_link_options(${TARGET} PRIVATE
            -static-libgcc
            -static-libstdc++
            -static
    )
endforeach()