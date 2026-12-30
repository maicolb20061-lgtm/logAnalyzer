#include<gtest/gtest.h>
#include<string>
#include"../LogExporter.h"
#include<map>
#include<vector>
#include<string>
#include<filesystem>
#include<fstream>
TEST(LogExporterTest,exportReport) {
    std::map<LogLevel,int> report{
        {LogLevel::ERROR,3}
        ,{LogLevel::WARNING,2}
        ,{LogLevel::INFO,5}
    };
    auto outTest = std::filesystem::temp_directory_path() / "test.txt";
    std::filesystem::remove(outTest);
    LogExporter::exportReport(report,outTest,"Test Report","Level","Count");
    ASSERT_TRUE(std::filesystem::exists(outTest));
    std::ifstream file(outTest);
    ASSERT_TRUE(file.is_open());
    std::stringstream buffer;
    buffer << file.rdbuf();
    const std::string content = buffer.str();
    EXPECT_NE(content.find("Test Report"),std::string::npos);
    EXPECT_NE(content.find("Level : ERROR\nCount : 3\n"),std::string::npos);
    EXPECT_NE(content.find("Level : WARNING\nCount : 2\n"),std::string::npos);
    EXPECT_NE(content.find("Level : INFO\nCount : 5\n"),std::string::npos);
}
TEST(LogExporterTest,exportVector) {
    std::vector<LogEntry> entries{
        {"2026-12-27 10:31:00",LogLevel::ERROR,"Connection fault"},
        {"2026-12-27 10:31:00",LogLevel::WARNING,"Unexpected behavior detected"},
        {"2026-12-27 10:31:00",LogLevel::INFO,"Connected"}
    };
    auto outTest = std::filesystem::temp_directory_path() / "test.txt";
    std::filesystem::remove(outTest);
    LogExporter::exportVector(entries,outTest,"Test Vector");
    ASSERT_TRUE(std::filesystem::exists(outTest));
    std::ifstream file(outTest);
    ASSERT_TRUE(file.is_open());
    std::stringstream buffer;
    buffer << file.rdbuf();
    const std::string content = buffer.str();
    EXPECT_NE(content.find("Test Vector"),std::string::npos);
    EXPECT_NE(content.find("Timestamp: 2026-12-27 10:31:00 Level: ERROR Message: Connection fault\n"),std::string::npos);
    EXPECT_NE(content.find("Timestamp: 2026-12-27 10:31:00 Level: WARNING Message: Unexpected behavior detected\n"),std::string::npos);
    EXPECT_NE(content.find("Timestamp: 2026-12-27 10:31:00 Level: INFO Message: Connected\n"),std::string::npos);
}
