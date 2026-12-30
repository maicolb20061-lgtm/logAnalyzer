#include "LogSearcher.h"
std::vector<LogEntry> LogSearcher::search(const std::vector<LogEntry>& v,const std::string& text) {
    std::vector<LogEntry> result;
    for (auto& i : v) {
        const auto& inspect = i.getMessage();
        if (inspect.find(text) != std::string::npos) {
            result.push_back(i);
        }

    }
    return result;
}
