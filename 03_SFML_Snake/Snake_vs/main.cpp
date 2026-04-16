#include "window.h"
#include "Snake.h"

#include "Neural_Network.h"
#include "Genetic_Algorithm.h"
#include "file.h"

#include <time.h>

int main()
{
    std::vector<int> Layer{24, 12, 12, 4};
    std::vector<float> Input(Layer.front());

    Neural_Network network(Layer);
    Window window(Layer);
    Snake snake;
    Genetic_Algorithm genetic(POPULATION, 1, mutation, Elitism_NUM, -1, 1, 0.001f);
    file file("Weight-Bias.csv");

    std::vector<float> temp;
    //total_Weight size = population * Weight_sum
    std::vector<std::vector<float>> new_Weight;
    temp.resize(network.Weight_sum);
    new_Weight.resize(POPULATION, temp);

    //total_Weight size = population * Bias_sum
    std::vector<std::vector<float>> new_Bias;
    temp.resize(Layer.size() - 1);
    new_Bias.resize(POPULATION, temp);

    double startTime = clock();

    while (window.isRunning())
    {
        for (auto pop = 0; pop < POPULATION; pop++)
        {
            snake.init();
            //TODO maybe network.init() didn't need
            //It may to hurry up
            network.init();

            if (genetic.iter == 1)
            {
                network.GenerateVector();
                network.saveVector(&new_Weight[pop], &new_Bias[pop]);
            }
            else
                network.loadVector(new_Weight[pop], new_Bias[pop]);

            while (snake.isAlive)
            {
                //update
                window.pollEvents();

                //Keyboard Control
                //TODO it might to fast to manipulate
                //snake.ChangeDir(window.pressedKey);
                //window.pressedKey = '\0';
                //snake.MoveTo();

                //computer control
                snake.Distance(&Input);
                network.Front_propagation(Input);
                snake.ChangeDir(network.Output());
                snake.MoveTo();

                if (snake.FinishedFlags)
                    getchar();

                //clear canvas
                window.clear();

                //Draw objects
                window.DrawFrame();
                window.DrawSnake(snake.Length, snake.x, snake.y);
                window.DrawApple(snake.applex, snake.appley);
                window.DrawNeuron(network.Neuron, network.Bias);
                window.DrawWeight(network.Weight);

                window.BoardText();
                window.updateScoreBoard(snake.Length - LENGTH_INIT);
                window.updateGenBoard(genetic.iter, pop, genetic.Best_fitness, LIMIT_STEP - snake.step);
                window.updateTimeBoard(startTime, clock());

                //Display
                window.display();
            }

            genetic.Fitness(snake.Length, pop, snake.step);
        }

        file.init();
        file.write(genetic.iter, genetic.fitness, new_Weight, new_Bias);

        if (snake.FinishedFlags)
            break;

        genetic.Run(new_Weight, new_Bias);
    }

    printf("End of Game!\n");
    return 0;
}