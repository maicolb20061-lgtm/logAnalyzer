 #include<gtest/gtest.h>
#include<fstream>
#include"../Statistics.h"
#include<string>
#include"../LogEntry.h"
#include<vector>

TEST(StatiscsTest,CountsLogLevels) {
 std::vector<LogEntry> entries{
  {"2026-12-27 10:31:00",LogLevel::ERROR,"Connection fault"},
  {"2026-12-27 10:31:00",LogLevel::ERROR,"Connection fault"},
  {"2026-12-27 10:31:00",LogLevel::INFO,"Connected"},
  {"2026-12-27 10:31:00",LogLevel::INFO,"Connected"}
 };
 Statistics statistics{entries};
 auto result = statistics.count();
 EXPECT_EQ(result.at(LogLevel::ERROR),2);
 EXPECT_EQ(result.at(LogLevel::INFO),2);
}