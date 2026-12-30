#include "LogAnalyzer.h"
std::map<std::string,int> LogAnalyzer::findRepeatedMessages(const std::vector<LogEntry>& entries) {
    std::map<std::string,int> result;
    for (auto& i: entries) {
        result[i.getMessage()]++;
    }
    auto i = result.begin();
    while (i!=result.end()) {
        if (i->second == 1) {
            i = result.erase(i);
        }
        else i++;
    }
    return result;
}
std::map<std::string,int> LogAnalyzer::countErrorsByHour(const std::vector<LogEntry>& entries) {
    std::map<std::string,int> result;
    std::string time;
    for (auto& i: entries) {
        if (i.getLevel() == LogLevel::ERROR) {
            size_t text = i.getTimestamp().find(":");
            if (text != std::string::npos) {
                 time = i.getTimestamp().substr(0,text);
                result[time]++;
            }
        }
    }
    return result;
}