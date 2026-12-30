#include "LogReader.h"
#include<fstream>
std::optional<LogEntry> LogReader::parseLine(const std::string& line) {
    std::string timestamp;
    std::string level;
    std::string message;
    size_t primero = line.find("|");
    if (primero != std::string::npos) {
        timestamp = line.substr(0,primero);
    }
    else {
        return std::nullopt;
    }
    size_t segundo = line.find("|",primero + 1);
    if (segundo != std::string::npos) {
        level = line.substr(primero + 1,segundo - primero - 1);
        message = line.substr(segundo + 1);
        LogLevel logLevel;
        if (level == "ERROR") {
            logLevel = LogLevel::ERROR;
        }
        else if (level == "WARNING") {
            logLevel = LogLevel::WARNING;
        }
        else if (level == "INFO") {
            logLevel = LogLevel::INFO;
        }
        else if (level == "DEBUG") {
            logLevel = LogLevel::DEBUG;
        }
        else {
            return std::nullopt;
        }
        return LogEntry(timestamp,logLevel,message);
    }
    else {
        return std::nullopt;
    }
}
std::vector<LogEntry> LogReader::parseFile(const std::string& filepath) {
    std::vector<LogEntry> v;
    std::ifstream file(filepath);
    std::string line;
    while (std::getline(file,line)) {
        auto entry = parseLine(line);
        if (entry != std::nullopt) {
            v.push_back(*entry);
        }
    }
    return v;
}