cmake_minimum_required(VERSION 3.29)

project(aoc_2026 CXX)

set(CMAKE_CXX_STANDARD 26)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

find_package(ctre CONFIG REQUIRED)
find_package(boost_multiprecision CONFIG REQUIRED)

add_library(aoc INTERFACE)
target_include_directories(aoc INTERFACE ${CMAKE_CURRENT_SOURCE_DIR}/include)
target_link_libraries(aoc INTERFACE ctre::ctre Boost::multiprecision)
target_compile_features(aoc INTERFACE cxx_std_26)

enable_testing()

function(aoc_day day)
    set(day_src ${CMAKE_CURRENT_SOURCE_DIR}/src/day-${day}.cpp)
    add_executable(day-${day} ${day_src})
    target_link_libraries(day-${day} PRIVATE aoc)

    set(day_test ${CMAKE_CURRENT_SOURCE_DIR}/tests/day-${day}_test.cpp)
    if(EXISTS ${day_test})
        add_executable(day-${day}-test ${day_test})
        target_link_libraries(day-${day}-test PRIVATE aoc)
        add_test(NAME day-${day} COMMAND day-${day}-test)
    endif()
endfunction()

aoc_day(1)
aoc_day(2)
aoc_day(3)
aoc_day(4)
aoc_day(6)
