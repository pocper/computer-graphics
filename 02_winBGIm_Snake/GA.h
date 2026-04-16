#include <Eigen/Dense>
using namespace Eigen;
#include <vector>
using namespace std;

class GA
{
public:
    int generation = 1;
    int population;
    int chosen_per_Gen;
    float Best_fitness;
    double mutation;
    int Weight_sum;
    // MatrixXf Highest_Fitness_Weight;

    vector<float> fitness;
    vector<int> term;

    GA(int _population, int _chosen_per_Gen, double _mutation, int _Weight_sum);
    void Fitness(int Now_pop, int length, int Now_step, float distance, int Length_Init);
    void Selection();
    void Crossover(int Item_sum, float *Weight_ADDR, float *New_Weight_ADDR);
    void Mutation(int Item_sum, float *New_Weight_ADDR);
    void GenBoard(int left, int top, int offset, float distance, int LIMIT_STEP, int Now_pop, int Now_step, int length, int Length_Init);
};