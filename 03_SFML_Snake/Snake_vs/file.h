#define _CRT_SECURE_NO_WARNINGS
#include <ctime>
#include <fstream>
#include <string>
#include <vector>
#include <iostream>
#include <iomanip>
#include <io.h>
#include "GlobalVariables.h"

class file
{
public:
    file(std::string fileName);

    std::fstream newFile;
    std::string FileName;

    time_t now;
    struct tm *nowTime;

    void init();
    void write(int generation, std::vector<float> fitness, std::vector<std::vector<float>> Weight, std::vector<std::vector<float>> Bias);
    void load();
};