#ifndef LOGANALIZER_LOGPARSER_H
#define LOGANALIZER_LOGPARSER_H
#include"LogEntry.h"
#include"LogLevel.h"
#include<optional>
#include<string>
#include<vector>
class LogReader {
public:
    static std::optional<LogEntry> parseLine(const std::string& line);
    static std::vector<LogEntry> parseFile(const std::string& file);
};


#endif //LOGANALIZER_LOGPARSER_H
