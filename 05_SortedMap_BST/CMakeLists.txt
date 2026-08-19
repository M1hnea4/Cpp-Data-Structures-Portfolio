cmake_minimum_required(VERSION 4.1)
project(BSTmap)

set(CMAKE_CXX_STANDARD 20)

add_executable(BSTmap
        App.cpp
        ExtendedTest.cpp
        ShortTest.cpp
        SMIterator.cpp
        SortedMap.cpp)
