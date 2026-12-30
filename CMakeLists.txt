cmake_minimum_required(VERSION 3.20)
project(logAnalyzer VERSION 1.0.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED on)
set(CMAKE_CXX_EXTENSIONS OFF)
add_executable(logAnalyzer main.cpp
        LogEntry.cpp
        LogEntry.h
        LogLevel.h
        LogReader.cpp
        LogReader.h
        Statistics.cpp
        Statistics.h
        LogSearcher.cpp
        LogSearcher.h
        LogFilter.cpp
        LogFilter.h
        LogAnalyzer.cpp
        LogAnalyzer.h
        LogExporter.cpp
        LogExporter.h
)

target_include_directories(logAnalyzer PRIVATE ${CMAKE_CURRENT_SOURCE_DIR})
if(CMAKE_CXX_COMPILER_ID STREQUAL "GNU")
    target_link_libraries(logAnalyzer PRIVATE stdc++exp)
endif()
option(LOGANALYZER_BUILD_TESTS "build unit and integration tests" OFF)
if(LOGANALYZER_BUILD_TESTS)
    include(FetchContent)
    FetchContent_Declare(
        googletest
        GIT_REPOSITORY https://github.com/google/googletest.git
        GIT_TAG v1.17.0
        GIT_SHALLOW TRUE
    )
    FetchContent_MakeAvailable(googletest)
    add_executable(Tests
        test/LogReaderTest.cpp
        LogEntry.cpp LogReader.cpp Statistics.cpp
        LogSearcher.cpp LogFilter.cpp LogAnalyzer.cpp
        LogExporter.cpp

        test/StatisticsTest.cpp
        test/LogSearcherTest.cpp
        test/LogFilterTest.cpp
        test/LogAnalyserTest.cpp
        test/LogExporterTest.cpp
        test/IntegrationTest.cpp)
    target_include_directories(Tests PRIVATE ${CMAKE_CURRENT_SOURCE_DIR})
target_link_libraries(Tests PRIVATE GTest::gtest_main)
    if(CMAKE_CXX_COMPILER_ID STREQUAL "GNU")
        target_link_libraries(Tests PRIVATE stdc++exp)
    endif()
    enable_testing()
    include(GoogleTest)
    gtest_discover_tests(Tests)
    endif()

