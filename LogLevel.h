
#ifndef LOGANALIZER_LOGLEVEL_H
#define LOGANALIZER_LOGLEVEL_H
#include<ostream>
#include<string>
enum class LogLevel {
    ERROR,
    WARNING,
    INFO,
    DEBUG
};
inline std::ostream& operator<<(std::ostream& out,LogLevel level) {
    std::string text = "UNKNOWN";
    switch (level) {
        case LogLevel::INFO : text = "INFO"; break;
        case LogLevel::WARNING : text = "WARNING"; break;
        case LogLevel::ERROR : text = "ERROR"; break;
        case LogLevel::DEBUG : text = "DEBUG"; break;
    }
    out<<text;
    return out;
}


#endif //LOGANALIZER_LOGLEVEL_H
