#include "LogFilter.h"
#include<algorithm>
std::vector<LogEntry> LogFilter::filterByLevel(const std::vector<LogEntry>& v,LogLevel level) {
    std::vector<LogEntry> result;
    for (auto& i : v) {
        if (i.getLevel() == level ) {
            result.push_back(i);
        }

    }
    return result;
}
void LogFilter::sortBySeverity(std::vector<LogEntry>& v) {
    std::sort(v.begin(),v.end(),[](const LogEntry& a,const LogEntry& b) {
        return a.getLevel()<b.getLevel();
    });
}