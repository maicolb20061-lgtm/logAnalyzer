#ifndef LOGANALIZER_LOGANALYZER_H
#define LOGANALIZER_LOGANALYZER_H
#include<map>
#include<vector>
#include<string>
#include"LogEntry.h"
struct LogAnalyzer {
    static std::map<std::string,int> findRepeatedMessages(const std::vector<LogEntry>& entries);
    static std::map<std::string,int> countErrorsByHour(const std::vector<LogEntry>& entries);
};
#endif //LOGANALIZER_LOGANALYZER_H
