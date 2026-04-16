#pragma once
#include <vector>
#include <string>
#include <algorithm>
#include <ctime>
#include <math.h>
#include <numeric>

class Neural_Network
{
private:
    //UP DOWN RIGHT LEFT
    char table[4] = {'W', 'A', 'S', 'D'};

public:
    Neural_Network(std::vector<int> layer);
    ~Neural_Network();

    int Layer_sum;
    int Neuron_sum;
    int Weight_sum;
    std::vector<int> Layer;

    std::vector<float> Neuron;
    std::vector<float> Weight;
    std::vector<float> Bias;

    void init();
    void SetVariables();
    void GenerateVector();

    void saveVector(std::vector<float> *new_Weight, std::vector<float> *new_Bias);
    void loadVector(std::vector<float> new_Weight, std::vector<float> new_Bias);

    void Front_propagation(std::vector<float> Input);
    std::vector<char> Output();
};
