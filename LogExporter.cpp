#include "LogExporter.h"
#include<fstream>
#include<print>
void LogExporter::exportVector(const std::vector<LogEntry>& v,const std::filesystem::path& filePath,const std::string& title) {
    std::ofstream file(filePath);
    if (!file) {
        std::println("Failed to open the output file");
        return;
    }
    file<<"======================"<<title<<"===================================\n\n";
    for (auto& i : v) {
        file<<"Timestamp: "<<i.getTimestamp()<<" Level: "<<i.getLevel()<<" Message: "<<i.getMessage()<<"\n"<<std::endl;
        if (file.fail()) {
            std::println("Failed to write the report");
            return;
        }
    }
    file<<"=====================================================================================\n";
    std::println("file opened successfully: {}",filePath.string());
}