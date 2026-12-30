#include"LogEntry.h"
#include<fstream>
#include"LogReader.h"
#include<print>
#include"Statistics.h"
#include"LogSearcher.h"
#include"LogFilter.h"
#include"LogAnalyzer.h"
#include"LogExporter.h"
#include<filesystem>
#include<iostream>
int main(int argc,char* argv[]){
    if (argc != 3) {
        std::cerr<<"Usage: logAnalyzer<input_file> <output_directory>\n";
        return 1;
    }
    std::filesystem::path inputPath{argv[1]};
    std::filesystem::path outputPath{argv[2]};
    std::filesystem::create_directories(outputPath);
    //validamos q sea valido el mensage
    auto entry = LogReader::parseFile(inputPath.string());
    std::println("{}",entry.size());
    std::filesystem::path outVector {outputPath / "LogReader.txt"};
    LogExporter::exportVector(entry,outVector,"LogParser Report");

    //vemos cuantas veces aparese cada problema
    Statistics statistics{entry};
    auto statist = statistics.count();
    std::filesystem::path outStatistics {outputPath / "Statistics.txt"};
    LogExporter::exportReport(statist,outStatistics,"LogStatistics Report","Level","Count");

    //buscamos los mensajes q coincidan
    auto search{LogSearcher::search(entry,"Database")};
    std::filesystem::path outSearch {outputPath / "LogSearcher.txt"};
    LogExporter::exportVector(search,outSearch,"LogSearcher Report");

    //obtenemos el mensaje q pedimos y lo ordenamos
    auto filter = LogFilter::filterByLevel(entry,LogLevel::ERROR);
    std::filesystem::path outFilter {outputPath / "LogFilter.txt"};
    LogExporter::exportVector(filter,outFilter,"LogFilter Report");

    //Organizar por severidad los errores
    LogFilter::sortBySeverity(entry);
    std::filesystem::path outSort {outputPath / "sortBySeverity.txt"};
    LogExporter::exportVector(entry,outSort,"Sort by Severity Report");


    //analizamos si se repiten los mensages
    auto repeat = LogAnalyzer::findRepeatedMessages(entry);

    std::filesystem::path outRepeated {outputPath / "findRepeatedMessages.txt"};
    LogExporter::exportReport(repeat,outRepeated,"Repeated Messages Report","Message","Occurrences");

    //contamos  si hubieron elemntos q diran error en la misma hora
    auto errorsByHour{LogAnalyzer::countErrorsByHour(entry)};
    std::filesystem::path outErrorsByHours {outputPath/"countErrorsByHour.txt"};
    LogExporter::exportReport(errorsByHour,outErrorsByHours,"Errors By Hours Report","Hour","Errors");


    return 0;
}