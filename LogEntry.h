#ifndef LOGANALIZER_LOGEENTRY_H
#define LOGANALIZER_LOGEENTRY_H
#include<string>
#include"LogLevel.h"
class LogEntry {
    std::string timestamp;
    LogLevel level;
    std::string message;
public:
    LogEntry(std::string m_timestamp,LogLevel m_level,std::string m_message);

    const std::string& getTimestamp()const;
    LogLevel getLevel()const;
    const std::string& getMessage()const;

};


#endif //LOGANALIZER_LOGEENTRY_H
