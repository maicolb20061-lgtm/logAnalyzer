#ifndef LOGANALIZER_LOGSEARCHER_H
#define LOGANALIZER_LOGSEARCHER_H
#include<vector>
#include"LogEntry.h"
#include<string>
struct LogSearcher {
    static std::vector<LogEntry> search(const std::vector<LogEntry>& v,const std::string& text);
};
#endif //LOGANALIZER_LOGSEARCHER_H
