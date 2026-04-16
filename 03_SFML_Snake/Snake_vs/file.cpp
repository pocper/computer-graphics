#include "file.h"

file::file(std::string fileName)
{
    FileName = fileName;
    now = 0;
    nowTime = nullptr;
}

void file::init()
{
    if (_access(FileName.c_str(), 00) == 0)
        newFile.open(FileName, std::ios::app);
    else
        newFile.open(FileName, std::ios::out);
}

void file::write(int generation, std::vector<float> fitness, std::vector<std::vector<float>> Weight, std::vector<std::vector<float>> Bias)
{
    time(&now);
    nowTime = localtime(&now);
    newFile << "Time"
            << ","
            << nowTime->tm_year + 1900 << "-" << nowTime->tm_mon + 1 << "-" << nowTime->tm_mday << ","
            << nowTime->tm_hour << ":" << nowTime->tm_min << ":" << nowTime->tm_sec << "\n";

    newFile << "generation"
            << "," << generation << "\n\n";

    for (auto pop = 0; pop < POPULATION; pop++)
    {
        newFile << "population"
                << "," << pop << ",,";
        newFile << "Fitness"
                << "," << std::setprecision(5) << fitness.at(pop) << "\n";
        newFile << "Weight"
                << "\n";
        for (size_t i = 0; i < Weight.front().size(); i++)
        {
            newFile << std::setprecision(5) << Weight.at(pop).at(i) << ",";
        }
        newFile << "\n";
        newFile << "Bias"
                << "\n";
        for (size_t i = 0; i < Bias.front().size(); i++)
        {
            newFile << std::setprecision(5) << Bias.at(pop).at(i) << ",";
        }
        newFile << "\n";
    }
    newFile << "\n";
    newFile.close();
}