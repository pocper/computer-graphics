#include <stdio.h>

#include "bgi/graphics.h"
#include "Snake.h"
#include "GA.h"
#include "NN.h"

#define tile 20
#define width 1200
#define height 800
#define Length_Init 3
// #define snake_windowH 580
// #define snake_windowW 580
#define snake_windowH 300
#define snake_windowW 300
#define LIMIT_STEP 300

#define Population 1000
#define chosen_per_Gen 100
#define mutation 0.2

#define NN_offset 1
#define Char_offset 25

// int Neurons[4] = {24, 10, 10, 4};
int Neurons[4] = {24, 18, 18, 4};

Snake s(tile, width, height, snake_windowW, snake_windowH, Length_Init, LIMIT_STEP);
NN N(sizeof(Neurons) / sizeof(int), Neurons);
GA g(Population, chosen_per_Gen, mutation, N.Weight_sum);

int main()
{
    double InputLayer[Neurons[0]];
    int Bias_sum = sizeof(Neurons) / sizeof(int) - 1;
    vector<float> Bias;
    Bias.assign(Bias_sum, 0);
    
    MatrixXf Weight = Weight.Zero(Population, N.Weight_sum);
    MatrixXf New_Weight = New_Weight.Zero(Population, N.Weight_sum);
    
    MatrixXf Bias_mat = Bias_mat.Zero(Population, Bias_sum);
    MatrixXf New_Bias_mat = Bias_mat.Zero(Population, Bias_sum);

    while (s.Continue)
    {
        for (int i = 0; i < Population; i++)
        {
            if (g.generation > 1)
            {
                N.Initialize('G', Weight.row(i).data());

                for (int j = 0; j < Bias_sum; j++)
                {
                    Bias[j] = Bias_mat(i, j);
                }
            }
            else
            {
                N.Initialize('B', &Bias[0]);
                vector<float> TempBias_v;
                TempBias_v.assign(&Bias[0], &Bias[0] + Bias_sum);
                Map<VectorXf> TempBias_m(&Bias[0], TempBias_v.size(), 1);
                Bias_mat.row(i) = TempBias_m;
            }

            while (s.live)
            {
                s.Distance(InputLayer);
                N.Front_propagation(&Bias[0], InputLayer);
                delay(10);
                s.Move('C', Neurons[sizeof(Neurons) / sizeof(int) - 1], N.Output);
                // s.Move('K', Neurons[sizeof(Neurons) / sizeof(int) - 1], N.Output);

                cleardevice();
                s.Graphic(NN_offset);
                N.Graphic(i, height);
                N.Description('D', 425, 340, Char_offset);
                N.Description('W', 190, 600, 3 * Char_offset);
                s.ScoreBoard(350, 600, Char_offset);
                g.GenBoard(350, 100, Char_offset, (s.window_width - s.DistanceToFood) / tile, LIMIT_STEP, i, s.step, s.length, Length_Init);
                swapbuffers();

                N.Initialize('N', 0);

                if (s.CloseWindow() == 0)
                {
                    return 0;
                }
                else if (s.live == 2)
                {
                    printf("Game Clear!\n");
                    return 0;
                }
            }
            Weight.row(i) = N.Weight;

            N.Initialize('W', 0);

            s.Initialize();
        }

        g.Selection();
        g.Crossover(N.Weight_sum, Weight.data(), New_Weight.data());
        g.Crossover(Bias_sum, Bias_mat.data(), New_Bias_mat.data());
        
        g.Mutation(N.Neuron_sum, Weight.data());
        g.Mutation(Bias_sum, Bias_mat.data());

        g.generation++;

        delay(1000);
    }

    return 0;
}