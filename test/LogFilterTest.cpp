 #include<gtest/gtest.h>
#include"../LogFilter.h"
#include<vector>
static const std::vector<LogEntry> entries{
 {"2026-12-27 10:31:00",LogLevel::ERROR,"Connection fault"},
 {"2026-12-27 10:31:00",LogLevel::ERROR,"Connection fault"},
 {"2026-12-27 10:31:00",LogLevel::INFO,"Connected"},
{"2026-12-27 10:31:00",LogLevel::WARNING,"Connected"},
 {"2026-12-27 10:31:00",LogLevel::INFO,"Connected"}
};
TEST(LogFilterTest,FilterByLevel) {

 auto filterByLevel = LogFilter::filterByLevel(entries, LogLevel::INFO);
 ASSERT_EQ(filterByLevel.size(),2);
 for (const auto& e: filterByLevel) {
  EXPECT_EQ(e.getLevel(),LogLevel::INFO);
 }
 auto filterByLevel1 = LogFilter::filterByLevel(entries, LogLevel::WARNING);
 ASSERT_EQ(filterByLevel1.size(),1);
 auto filterByLevelVoid = LogFilter::filterByLevel(entries,LogLevel::DEBUG);
 EXPECT_TRUE(filterByLevelVoid.empty());
}
 TEST(LogFilterTest,sortBySeverity){
 auto copy = entries;
 LogFilter::sortBySeverity(copy);
 ASSERT_EQ(copy.size(),5);
 EXPECT_EQ(copy[0].getLevel(),LogLevel::ERROR);
 EXPECT_EQ(copy[1].getLevel(),LogLevel::ERROR);
 EXPECT_EQ(copy[2].getLevel(),LogLevel::WARNING);
 EXPECT_EQ(copy[3].getLevel(),LogLevel::INFO);
 EXPECT_EQ(copy[4].getLevel(),LogLevel::INFO);
}