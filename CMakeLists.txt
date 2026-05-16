cmake_minimum_required(VERSION 3.20)
project(AGENT-breakthrough)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

if(NOT CMAKE_BUILD_TYPE)
    set(CMAKE_BUILD_TYPE Release)
endif()

set(CMAKE_CXX_FLAGS_RELEASE "-O3 -DNDEBUG")

if(NOT CMAKE_CXX_COMPILER_ID STREQUAL "MSVC")
    set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} \
        -funroll-loops \
        -finline-functions \
        -fomit-frame-pointer \
    ")
    if(NOT DEFINED PORTABLE_BUILD OR NOT PORTABLE_BUILD)
        set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -march=native -mtune=native")
    endif()
endif()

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

set(BREAK_TARGETS AGENT-breakthrough)

if(WIN32)
    add_executable(AGENT-mediator mediator.cpp)
    target_link_libraries(AGENT-mediator PRIVATE common)
    list(APPEND BREAK_TARGETS AGENT-mediator)
endif()

if(NOT CMAKE_CXX_COMPILER_ID STREQUAL "MSVC")
    foreach(TARGET ${BREAK_TARGETS})
        target_link_options(${TARGET} PRIVATE
                -static-libgcc
                -static-libstdc++
        )
    endforeach()
endif()
