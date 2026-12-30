#include<gtest/gtest.h>
#include<filesystem>
#include<vector>
#include<string>
#include<map>
#include"../LogReader.h"
#include"../Statistics.h"
#include"../LogSearcher.h"
#include"../LogFilter.h"
#include"../LogAnalyzer.h"
#include"../LogExporter.h"
TEST(IntegrationTest,LogAnalyzer) {
    std::filesystem::path inputPath{"D:/programacion/proyectos C++/Analizador de archivos/log_analyzer_test.txt"};
    ASSERT_TRUE(std::filesystem::exists(inputPath));
    LogReader logParser;
    auto entry = logParser.parseFile(inputPath.string());
    EXPECT_FALSE(entry.empty());

    Statistics statistics{entry};
    auto statist = statistics.count();
    EXPECT_FALSE(statist.empty());

    auto search{LogSearcher::search(entry,"Database")};
    EXPECT_FALSE(search.empty());

    auto filter = LogFilter::filterByLevel(entry,LogLevel::ERROR);
    LogFilter::sortBySeverity(filter);
    EXPECT_FALSE(filter.empty());

    auto repeat = LogAnalyzer::findRepeatedMessages(entry);
    EXPECT_FALSE(repeat.empty());

    auto errorsByHour{LogAnalyzer::countErrorsByHour(entry)};
    EXPECT_FALSE(errorsByHour.empty());

    auto outLogReader = std::filesystem::temp_directory_path() / "LogReader.txt";
    std::filesystem::remove(outLogReader);
    LogExporter::exportVector(entry,outLogReader,"Test Report");
    ASSERT_TRUE(std::filesystem::exists(outLogReader));

    auto outStatistics = std::filesystem::temp_directory_path() / "Statistics.txt";
    std::filesystem::remove(outStatistics);
    LogExporter::exportReport(statist,outStatistics,"LogStatistics Report","Level","Count");
    ASSERT_TRUE(std::filesystem::exists(outStatistics));

    auto outSearcher = std::filesystem::temp_directory_path() / "LogSearcher.txt";
    std::filesystem::remove(outSearcher);
    LogExporter::exportVector(search,outSearcher,"Test Report");
    ASSERT_TRUE(std::filesystem::exists(outSearcher));

    auto outFilter = std::filesystem::temp_directory_path() / "LogFilter.txt";
    std::filesystem::remove(outFilter);
    LogExporter::exportVector(entry,outFilter,"Test Report");
    ASSERT_TRUE(std::filesystem::exists(outFilter));

    auto outRepeat = std::filesystem::temp_directory_path() / "findRepeatedMessages.txt";
    std::filesystem::remove(outRepeat);
    LogExporter::exportReport(repeat,outRepeat,"Repeated Messages Report","Message","Occurrences");
    ASSERT_TRUE(std::filesystem::exists(outRepeat));

    auto outErrorByHour = std::filesystem::temp_directory_path() / "errorsByHour.txt";
    std::filesystem::remove(outErrorByHour);
    LogExporter::exportReport(errorsByHour,outErrorByHour,"Errors By Hours Report","Hour","Errors");
    ASSERT_TRUE(std::filesystem::exists(outErrorByHour));

}