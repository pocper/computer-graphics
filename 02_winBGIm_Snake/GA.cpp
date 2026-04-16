#include "bgi/graphics.h"
#include "GA.h"
#include "NN.h"
#include <time.h>
#include <Eigen/Dense>
using namespace Eigen;
#include <algorithm>
#include <vector>
#include <numeric>

GA::GA(int _population, int _chosen_per_Gen, double _mutation, int _Weight_sum)
{
    population = _population;
    chosen_per_Gen = _chosen_per_Gen;
    mutation = _mutation;
    Weight_sum = _Weight_sum;
    fitness.assign(population, 0);
    term.assign(chosen_per_Gen, 0);
    srand(time(NULL));
}

void GA::Fitness(int Now_pop, int length, int Now_step, float distance, int Length_Init)
{
    // printf("distance=%f\n", (length - 2) * distance);
    fitness[Now_pop] = 1000 * (length - Length_Init) + distance + Now_step;
    // printf("fitness=%lf\n", fitness[Now_pop]);

    if (fitness[Now_pop] > Best_fitness)
    {
        Best_fitness = fitness[Now_pop];
    }
}

void GA::Selection()
{
    //Roulette Wheel Selection
    int sum = accumulate(fitness.begin(), fitness.end(), 0);

    float rate;

    for (auto i = 0; i < chosen_per_Gen; i++)
    {
        rate = (float)rand() / RAND_MAX;

        for (auto j = 0; j < fitness.size(); j++)
        {
            rate -= (float)fitness[j] / sum;
            if (rate < 0)
            {
                term[i] = j;
                break;
            }
        }
    }

    //old version of selection
    // VectorXf temp_Fitness_Weight;
    // int temp_fitness[chosen_per_Gen] = {0};
    // Highest_Fitness_Weight = MatrixXf::Zero(chosen_per_Gen, Weight_sum);
    // temp_Fitness_Weight = VectorXf::Zero(Weight_sum);
    // for (int i = 0; i < Weight_sum; i++)
    // {
    //     temp_Fitness_Weight(i) = *(Weight + i);
    // }
    // if (fitness > temp_fitness[chosen_per_Gen - 1])
    // {
    //     temp_fitness[chosen_per_Gen - 1] = fitness;
    //     Highest_Fitness_Weight.row(chosen_per_Gen - 1) = temp_Fitness_Weight;
    // }
    // //sort Fitness and Weight
    // for (int i = chosen_per_Gen - 1; i > 0; i--)
    // {
    //     if (temp_fitness[i] > temp_fitness[i - 1])
    //     {
    //         //Fitness Higher to Lower
    //         temp_fitness[chosen_per_Gen] = temp_fitness[i - 1];
    //         temp_fitness[i - 1] = temp_fitness[i];
    //         //Weight Higher to Lower
    //         temp_Fitness_Weight = Highest_Fitness_Weight.row(i);
    //         Highest_Fitness_Weight.row(i) = Highest_Fitness_Weight.row(i - 1);
    //         Highest_Fitness_Weight.row(i - 1) = temp_Fitness_Weight;
    //     }
    // }
    // for (int i = 0; i < chosen_per_Gen; i++)
    // {
    //     printf("temp_fitness[%d]=%d\n", i, temp_fitness[i]);
    // }
    // printf("\n");
}

void GA::Crossover(int Item_sum, float *Weight_ADDR, float *New_Weight_ADDR)
{
    Map<MatrixXf> Weight(Weight_ADDR, population, Item_sum);

    MatrixXf New_Weight = New_Weight.Zero(population, Item_sum);

    //Arithmetic Crossover
    double alpha;
    int temp_sum = 0;
    // printf("Item_sum=%d\n", Item_sum);
    // delay(5000);
    // for (int i = 0; i < population; i++)
    for (int i = 0; i < population; i++)
    {
        alpha = (double)rand() / RAND_MAX;

        // for (int j = 0; j < 10; j++)
        for (int j = 0; j < Item_sum; j++)
        {
            New_Weight(i, j) = (1 - alpha) * Weight(term[temp_sum], j) + alpha * Weight(term[temp_sum + 1], j);
            // printf("New(%d,%d) = %lf\n", i, j, New_Weight(i, j));
        }

        if (temp_sum >= (chosen_per_Gen - 2))
        {
            temp_sum = 0;
        }
        else
        {
            temp_sum += 2;
        }
    }

    Map<MatrixXf>(New_Weight_ADDR, population, Item_sum) = New_Weight;
}

void GA::Mutation(int Item_sum, float *New_Weight_ADDR)
{
    int start, end, temp;
    // double test_Rate;

    for (int i = 0; i < population; i++)
    {
        // test_Rate = (double)rand() / RAND_MAX;
        if (((double)rand() / RAND_MAX) < mutation)
        {

            // printf("In Mutation\n");

            start = round((double)rand() / RAND_MAX * Weight_sum);
            end = round((double)rand() / RAND_MAX * Weight_sum);
            if (start > end)
            {
                temp = end;
                end = start;
                start = temp;
            }

            for (int j = start; j < end; j++)
            {
                New_Weight_ADDR[j] = (float)2 * rand() / RAND_MAX - 1;
            }

            /*
            //0~404 random choose start and end
            start = round((double)rand() / RAND_MAX * Weight_sum);
            end = round((double)rand() / RAND_MAX * Weight_sum);
            if (start > end)
            {
                temp = end;
                end = start;
                start = temp;
            }
            // printf("start =%d end=%d\n", start, end);

            random_shuffle(&New_Weight_ADDR[i * Weight_sum + start], &New_Weight_ADDR[i * Weight_sum + end]);
            */
        }
    }
}

void GA::GenBoard(int left, int top, int offset, float distance, int LIMIT_STEP, int Now_pop, int Now_step, int length, int Length_Init)
{
    char str[20];
    setcolor(15);

    //Generation
    sprintf(str, "GEN : %3d", generation);
    outtextxy(left, top, str);

    //Population
    sprintf(str, "POP : %3d", Now_pop);
    outtextxy(left, top + offset, str);

    //Fitness
    Fitness(Now_pop, length, Now_step, distance, Length_Init);
    sprintf(str, "BEST FITNESS : %3.1f", Best_fitness);
    outtextxy(left, top + 2 * offset, str);

    //Moves left
    sprintf(str, "MOVES LEFT : %3d", LIMIT_STEP - Now_step);
    outtextxy(left, top + 3 * offset, str);
}
