#include <SFML/Graphics.hpp>
#include <vector>
#include <string>
#include <math.h>
#include <numeric>
#include <iostream>
#include "GlobalVariables.h"

#define PI 3.14159265f
#define rad2degree(rad) (rad * 180.0f / PI)
#define BLOCKSPACING 2

class Window
{
private:
    //Window variable
    sf::RenderWindow* window_ptr;
    sf::Event event;

    //structure
    struct Position
    {
        int x;
        int y;
    };

    struct RGB
    {
        int R;
        int G;
        int B;
    };

    int HighestScore;

    //DrawNeuronNetwork parameter
    int Layer_sum;
    std::vector<int> Layer;
    std::vector<int> offset_y;

public:
    //Constructor Deconstructor
    Window(std::vector<int> layer);
    ~Window();

    //Variables
    char pressedKey;

    //Accessor
    bool const isRunning() const;

    //Initialize
    void initWindow();
    void initVariables();
    void initNeuronNetwork();

    //update
    void pollEvents();
    void updateGenBoard(int generation, int population, float bestFitness, int stepLeft);
    void updateScoreBoard(int score);
    void OutputText();
    void NetworkText();
    void BoardText();

    //Function
    void clear();
    void display();

    void DrawLines(Position pos_from, Position pos_to, RGB color);
    void DrawRectangle(Position pos, int Size, RGB color);
    void DrawCircle(Position pos, int radius, RGB color);

    void DrawFrame();
    void DrawSnake(int length, std::vector<int> x, std::vector<int> y);
    void DrawApple(int Applex, int Appley);
    void DrawNeuron(std::vector<float> Neuron, std::vector<float> Bias);
    void DrawWeight(std::vector<float> Weight);
    void DrawText(Position pos, RGB color, std::string str);
    void updateTimeBoard(double startTime, double endTime);
};