#ifndef LOGANALIZER_LOGEXPORTER_H
#define LOGANALIZER_LOGEXPORTER_H
#include<map>
#include<string>
#include<vector>
#include<filesystem>
#include"LogLevel.h"
#include<print>
#include<fstream>
#include"LogEntry.h"

class LogExporter {
public:
    template<typename T>
    static void exportReport(const std::map<T,int>& report,const std::filesystem::path& filePath,
        const std::string& title,const std::string& keyLabel,const std::string& valueLabel) {
        std::ofstream file(filePath);
        if (!file) {
            std::println("Failed to open the output file");
            return;
        }
        file<<"======================"<<title<<"===================================\n\n";
        for (auto& i : report) {
            file<<keyLabel<<" : "<<i.first <<"\n"<<valueLabel<<" : "<<i.second<<"\n"<<std::endl;
            if (file.fail()) {
                std::println("Failed to write the report");
                return;
            }
        }
        file<<"=====================================================================================\n";
        std::println("file opened successfully: {}",filePath.string());
    }
    static void exportVector(const std::vector<LogEntry>& v,const std::filesystem::path& filePath,const std::string& title);
};

#endif //LOGANALIZER_LOGEXPORTER_H
