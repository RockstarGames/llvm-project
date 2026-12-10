cmake_minimum_required(VERSION 3.20)
project(baitcoin_ledger_sim LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_executable(ledger_demo src/ledger_sim.cpp)
target_include_directories(ledger_demo PRIVATE src)

add_executable(ledger_tests tests/ledger_tests.cpp)
target_include_directories(ledger_tests PRIVATE src)

enable_testing()
add_test(NAME ledger_invariants COMMAND ledger_tests)
