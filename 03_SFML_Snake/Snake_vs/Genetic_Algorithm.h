#pragma once
#include <vector>
#include <time.h>
#include <math.h>
#include <algorithm>
#include <random>
#include <string>
#include "GlobalVariables.h"

class Genetic_Algorithm
{
private:
    std::vector<std::vector<std::string>> Selected_Weight;
    std::vector<std::vector<std::string>> Selected_Bias;

    std::vector<std::vector<std::string>> Gene_Weight;
    std::vector<std::vector<std::string>> Gene_Bias;
    std::vector<int> select_term;

    //Variables
    int popSize;
    float cross_rate;
    float mutate_rate;
    int elitism_num;
    int minval;
    int maxval;
    int gene_len;
    // int max_iter;
    float precision;

    int selected_num;

    void Encoding(std::vector<std::vector<float>> old_Weight, std::vector<std::vector<float>> old_Bias);
    void Decoding(std::vector<std::vector<float>> *new_Weight, std::vector<std::vector<float>> *new_Bias);

    void initVariables();
    void SetVariables(int Weight_sum, int Bias_sum);

    void ConvertVector2String(std::vector<std::vector<float>> Weight, std::vector<std::vector<float>> Bias);

public:
    //Constructor Deconstructor
    Genetic_Algorithm(int _popSize, float _cross_rate, float _mutate_rate, int _elitism_num,
                      int _minval, int _maxval,float _precision);
    ~Genetic_Algorithm();

    //Variables
    int iter = 1;
    float Best_fitness;

    //Vector
    std::vector<float> fitness;

    void Run(std::vector<std::vector<float>> &Weight, std::vector<std::vector<float>> &Bias);

    //Fitness -> Selection -> Crossover -> Mutation
    void Fitness(int length, int Now_pop, int Now_step);
    void Selection();
    void Crossover();
    void Mutation();
};