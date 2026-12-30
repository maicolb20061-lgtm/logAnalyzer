#ifndef LOGANALIZER_LOGFILTER_H
#define LOGANALIZER_LOGFILTER_H
#include"LogEntry.h"
#include<vector>
#include"LogLevel.h"
struct LogFilter {
    static std::vector<LogEntry> filterByLevel(const std::vector<LogEntry>& v,LogLevel level);
    static void sortBySeverity(std::vector<LogEntry>& v);
};
#endif //LOGANALIZER_LOGFILTER_H
