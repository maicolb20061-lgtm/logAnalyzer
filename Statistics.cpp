#include "Statistics.h"
Statistics::Statistics(std::vector<LogEntry> m_log):
log{std::move(m_log)} {}
std::map<LogLevel,int> Statistics::count()const {
    std::map<LogLevel,int> count;
    for (auto& i: log) {
        count[i.getLevel()]++;
    }
    return count;
}
