 #include<gtest/gtest.h>
#include<fstream>
#include"../LogReader.h"
#include<string>
class LogReaderTest: public testing::TestWithParam<std::string> {};
TEST_P(LogReaderTest,RejectsInvalidLines) {
    LogReader reader;
    auto result = reader.parseLine(GetParam());
    EXPECT_FALSE(result.has_value());
}
INSTANTIATE_TEST_SUITE_P(InvalidLines, LogReaderTest,
    testing::Values(
        "esta linea no es valida",
        "2026-12-27 10:31:00|TRACE|Connected",
        "2026-12-27 10:31:00INFOConnected\n"
    ));
TEST(ProgramaTest,LeeUnArchivo) {
    std::ofstream file("prueba.txt");
    file<<"2026-12-27 10:30:00|ERROR|Connection fault\n";
    file<<"2026-12-27 10:31:00|INFO|Connected\n";
    file<<"2026-12-27 10:31:00INFOConnected\n";
    file<<"2026-12-27 10:31:00|TRACE|Connected\n";
    file.close();
    LogReader reader;
    auto records = reader.parseFile("prueba.txt");
    ASSERT_EQ(records.size(), 2);
    EXPECT_EQ(records[0].getLevel(),LogLevel::ERROR);
    EXPECT_EQ(records[1].getMessage(),"Connected");

}
