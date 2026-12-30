#ifndef LOGANALIZER_STATISTICS_H
#define LOGANALIZER_STATISTICS_H
#include"LogEntry.h"
#include<vector>
#include<map>
#include"LogLevel.h"
class Statistics {
    std::vector<LogEntry> log;
public:
    Statistics(std::vector<LogEntry> m_log);
    std::map<LogLevel,int> count()const;
};
#endif //LOGANALIZER_STATISTICS_H
