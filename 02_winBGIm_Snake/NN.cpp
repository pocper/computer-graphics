#include <math.h>
#include <string>
#include <Eigen/Dense>
#include "bgi/graphics.h"
#include "NN.h"
#include "GA.h"
using namespace Eigen;
#include <iostream>
#include <vector>
using namespace std;

NN::NN(int _Layer, int *_arr)
//size 為Layer數 //arr[]為每個array數
{
    Layer = _Layer;
    arr = _arr;
    // printf("arr[Layer-1]=%d\n", arr[Layer - 1]);
    Output = (float *)malloc(arr[Layer - 1] * sizeof(float));
    // Population = _Population;

    //count the number of Neuron and Weight
    for (char i = 0; i < Layer; i++)
    {
        Neuron_sum += (i != Layer - 1) ? arr[i] + 1 : arr[i];
        // printf("%d)Neuron=%d\n", i, Neuron_sum);
        if (i < Layer - 1)
        {
            Weight_sum += (arr[i] + 1) * arr[i + 1];
        }
    }
    // printf("Weight_sum=%d\n", Weight_sum);
    // printf("Neuron_sum=%d\n", Neuron_sum);

    Initialize('A', 0);
}

double NN::Sigmoid(double num)
{
    return 1 / (1 + exp(-num));
}

void NN::Front_propagation(float *Bias, double *Input)
{
    // printf("Now_pop=%d\n", Now_pop);
    // printf("population=%d\n", population);
    // for (int i = 0; i < 3; i++)
    // {
    //     // printf("addr(%d)=%x\n", i, &Bias[i]);
    //     printf("Bias(%d)=%lf\n", i, Bias[i * population]);
    // }
    // delay(1000);
    // printf("\n");
    //put value in Activation
    for (char i = 0; i < arr[0]; i++)
    {
        // printf("Input[%d]=%lf\n", i, Input[i]);
        Activation(i) = Input[i];
    }
    // printf("\n");
    // delay(1000);

    //calculate Activation
    int temp_WeightSum = 0;
    int temp_NeuronsSum = 0;

    for (char i = 0; i < Layer; i++) //i = ith columns              |    ------------>i
    {                                //j = Activation in i cols     |    |
        if (i == 0)                  //k = Activation in i-1 cols   >k   >j
        {
            Activation(i) = Bias[i];
            // Activation(i) = (float)2 * rand() / RAND_MAX - 1;
        }

        else if (i < (Layer - 1))
        {
            Activation(temp_NeuronsSum) = Bias[i];
            // Activation(temp_NeuronsSum) = (float)2 * rand() / RAND_MAX - 1;
            temp_NeuronsSum += arr[i - 1] + 1;

            for (char j = 1; j < arr[i] + 1; j++)
            {
                for (int k = 0; k < arr[i - 1] + 1; k++)
                {
                    temp_WeightSum++;
                    Activation(temp_NeuronsSum + j) += Weight(temp_WeightSum - 1) * Activation(temp_NeuronsSum - arr[i - 1] + k - 1);
                    // printf("A(%d) += W(%d) * A(%d)\n", temp_NeuronsSum + j, temp_WeightSum - 1, temp_NeuronsSum - arr[i - 1] + k - 1);
                }

                if (j != 1)
                {
                    // printf("temp_NeuronsSum+%d=%d\n", j, temp_NeuronsSum + j);
                    Activation(temp_NeuronsSum + j) = Sigmoid(Activation(temp_NeuronsSum + j));
                }
            }
        }
        else
        {
            // Activation(temp_NeuronsSum) = (float)2 * rand() / RAND_MAX - 1;
            Activation(temp_NeuronsSum) = Bias[i];
            temp_NeuronsSum += arr[i - 1] + 1;

            for (char j = 0; j < arr[i]; j++)
            {
                for (int k = 0; k < arr[i - 1] + 1; k++)
                {
                    temp_WeightSum++;
                    Activation(temp_NeuronsSum + j) += Weight(temp_WeightSum - 1) * Activation(temp_NeuronsSum - arr[i - 1] + k - 1);
                    // printf("A(%d) += W(%d) * A(%d)\n", temp_NeuronsSum + j, temp_WeightSum - 1, temp_NeuronsSum - arr[i - 1] + k - 1);
                }
                Activation(temp_NeuronsSum + j) = Sigmoid(Activation(temp_NeuronsSum + j));
            }
        }
        // printf("\n");
        // delay(2000);
    }
    // printf("temp_NeuronsSum=%d\n", temp_NeuronsSum);

    //output
    VectorXf temp_Output(arr[Layer - 1]);

    for (int i = arr[Layer - 1]; i > 0; i--)
    {
        temp_Output(arr[Layer - 1] - i) = Activation(Neuron_sum - i);
        // printf("Output[%d]=%lf\n", arr[Layer - 1] - i, temp_Output(arr[Layer - 1] - i));
    }

    Output = temp_Output.data();

    // printf("Neurons\n");
    // for (int i = 0; i < Neuron_sum; i++)
    // {
    //     printf("%d)%lf\n", i, Activation(i));
    // }
    // for (int i = 0; i < Weight_sum; i++)
    // {
    //     printf("%d)%lf\n", i, Weight(i));
    // }
    // Graphic();
}

void NN::Graphic(int Now_pop, int height)
{
    int radius = 10;
    int offsetx = 100;
    int offsety[4];
    int spacingx = 100;
    int spacingy = 25;
    
    offsety[0] = height / 2 - arr[0] / 2 * spacingy;
    for (int i = 0; i < Layer - 1; i++)
    {
        offsety[i + 1] = offsety[i] + ((arr[i] - arr[i + 1]) / 2) * spacingy;
    }
    
    int temp_Activation = 0;
    int temp_Weights = 0;
    int circlex, circley;

    for (int i = 0; i < Layer; i++)
    {
        for (int j = 0; j < ((i < Layer - 1) ? (arr[i] + 1) : arr[i]); j++)
        {
            // printf("Layer=%d Down num=%d\n", i, j);
            circlex = offsetx + spacingx * i;
            circley = offsety[i] + spacingy * j;

            if (Activation(temp_Activation) < 0.5)
            { //white
                // printf("Activation(%2d)=%.3lf white\n", temp_Activation, Activation(temp_Activation));
                CircleColorSet(255, 255, 255, circlex, circley, radius);
            }
            else
            { //lawngreen
                // printf("Activation(%2d)=%.3lf lawngreen\n", temp_Activation, Activation(temp_Activation));
                CircleColorSet(124, 252, 0, circlex, circley, radius);
            }
            
            temp_Activation++;

            // The last layer don't need to draw weight line!
            if(i==(Layer-1))
                continue;

            for (int k = ((i < (Layer - 2)) ? 1 : 0); k < ((i < (Layer - 2)) ? (arr[i + 1] + 1) : arr[i + 1]); k++)
            {
                if (Weight(temp_Weights) < 0)
                { //light red
                    setcolor(COLOR(255, 69, 0));
                }
                else
                { //light blue
                    setcolor(COLOR(0, 0, 255));
                }

                // printf("From i=%2d j=%2d To i+1=%2d k=%2d\n", i, j, i + 1, k);
                line(offsetx + spacingx * i + radius, offsety[i] + spacingy * j,
                     offsetx + spacingx * (i + 1) - radius, offsety[i + 1] + spacingy * k);
                temp_Weights++;
            }
        }
    }
    // printf("\n");
    // delay(10000);
}

void NN::Description(char type, int left, int top, int offset)
{
    char str1[4][20] = {"Up", "Left", "Down", "Right"};
    char str2[2][20] = {"RED < 0", "BLUE > 0"};

    if (type == 'D')
    {
        setcolor(WHITE);
        for (int i = 0; i < 4; i++)
        {
            // sprintf(str, str[i]);
            outtextxy(left, top + i * offset, str1[i]);
        }
    }
    else if (type == 'W')
    {
        setcolor(COLOR(255, 69, 0));
        outtextxy(left, top, str2[0]);
        setcolor(COLOR(0, 191, 255));
        outtextxy(left + offset, top, str2[1]);
    }
}

void NN::CircleColorSet(int R, int G, int B, int circlex, int circley, int radius)
{
    setcolor(COLOR(255, 255, 255));
    setfillstyle(SOLID_FILL, COLOR(R, G, B));
    circle(circlex, circley, radius);
    floodfill(circlex, circley, COLOR(255, 255, 255));
    setcolor(COLOR(0, 0, 0));
}

void NN::Initialize(char str, float *New_Weight_ADDR)
{
    //Calculate Neurons value
    if (str == 'A') // Activation and Weight Clear
    {
        Activation = Activation.Zero(Neuron_sum); //(Layer-1) is zeros
        Weight = Weight.Random(Weight_sum);
    }
    else if (str == 'N') // Activation Clear
    {
        Activation = Activation.Zero(Neuron_sum); //(Layer-1) is zeros
    }
    else if (str == 'W') // Weight Clear
    {
        Weight = Weight.Random(Weight_sum);
    }
    else if (str == 'G') //Save Weight
    {
        vector<float> New_Weight_v;
        New_Weight_v.assign(New_Weight_ADDR, New_Weight_ADDR + Weight_sum);

        Map<VectorXf> New_Weight_m(New_Weight_ADDR, New_Weight_v.size(), 1);
        Weight = New_Weight_m;
    }
    else if (str == 'B')
    {
        for (int i = 0; i < Layer - 1; i++)
        {
            New_Weight_ADDR[i] = (float)2 * rand() / RAND_MAX - 1;
        }
    }
    else if(str=='Z'){
        
    }
}