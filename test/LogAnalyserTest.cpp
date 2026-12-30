#include<gtest/gtest.h>
#include"../LogAnalyzer.h"
#include"../LogEntry.h"
#include<string>
#include<vector>
static const std::vector<LogEntry> entries{
    {"2026-12-27 10:31:00",LogLevel::ERROR,"Connection failed"},
    {"2026-12-27 10:31:00",LogLevel::ERROR,"Connection failed"},
    {"2026-12-27 11:31:00",LogLevel::ERROR,"Database error"},
    {"2026-12-27 11:34:00",LogLevel::ERROR,"Connected"},
    {"2026-12-27 12:30:00",LogLevel::DEBUG,"Connected"},
    {"2026-12-27 13:29:00",LogLevel::WARNING,"Unexpected behavior detected"},
    {"2026-12-27 10:29:00",LogLevel::ERROR,"Connected"}
};
TEST(LogAnalyserTest,findsRepeatedMessages) {
    auto findRepeatedMessage = LogAnalyzer::findRepeatedMessages(entries);
    ASSERT_EQ(findRepeatedMessage.size(),2);
}


TEST(LogAnalyserTest,EmptyImput) {
    std::vector<LogEntry> entries2;
    auto voidMap = LogAnalyzer::findRepeatedMessages(entries2);
    EXPECT_TRUE(voidMap.empty());
}
TEST(LogAnalyserTest,noReports) {
    std::vector<LogEntry> entries3{
        {"2026-12-27 10:31:00",LogLevel::ERROR,"Connection failed"},
        {"2026-12-27 10:31:00",LogLevel::DEBUG,"Debugging mode enabled"},
        {"2026-12-27 10:31:00",LogLevel::WARNING,"Unexpected behavior detected"},
        {"2026-12-27 10:31:00",LogLevel::INFO,"Connected"}
    };
    auto voidMap2 = LogAnalyzer::findRepeatedMessages(entries3);
    EXPECT_TRUE(voidMap2.empty());
}
TEST(LogAnalyserTest,countErrorsByHours) {
    auto findHours = LogAnalyzer::countErrorsByHour(entries);
    ASSERT_EQ(findHours.size(),2);
    std::map<std::string,int> hours{
        {"2026-12-27 10",3},
        {"2026-12-27 11",2},
    };
    EXPECT_EQ(findHours,hours);
}
