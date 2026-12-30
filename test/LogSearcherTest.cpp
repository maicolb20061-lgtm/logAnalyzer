 #include<gtest/gtest.h>
#include"../LogSearcher.h"
#include<string>
#include"../LogEntry.h"
#include<vector>

TEST(LogSearcherTest,FindsMatchingMessages) {
 std::vector<LogEntry> entries{
  {"2026-12-27 10:31:00",LogLevel::ERROR,"Connection fault"},
  {"2026-12-27 10:31:00",LogLevel::ERROR,"Connection fault"},
  {"2026-12-27 10:31:00",LogLevel::INFO,"Connected"},
  {"2026-12-27 10:31:00",LogLevel::INFO,"Connected"}
 };
 auto search = LogSearcher::search(entries,"Connected");
 ASSERT_EQ(search.size(),2);
 auto search1 = LogSearcher::search(entries,"Disconnected");
 ASSERT_EQ(search1.size(),0);
 auto search2 = LogSearcher::search(entries,"Connect");
 ASSERT_EQ(search2.size(),4);
}