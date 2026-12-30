#include "LogEntry.h"
#include<utility>
LogEntry::LogEntry(std::string m_timestamp,LogLevel m_level,std::string m_message):
timestamp{std::move(m_timestamp)},
level{std::move(m_level)},
message{std::move(m_message)}
{}
const std::string& LogEntry::getTimestamp()const {
    return timestamp;
}
LogLevel LogEntry::getLevel()const {
    return level;
}
const std::string& LogEntry::getMessage()const {
    return message;
}
