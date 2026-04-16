#pragma once
#include <vector>
#include <algorithm>
#include <string>
#include <time.h>
#include <math.h>
#include "GlobalVariables.h"

class Snake
{
private:
    // int delay_counter = 0;
    int dx;
    int dy;

public:
    //Constructor Deconstructor
    Snake();
    ~Snake();

    //snake position
    std::vector<int> x;
    std::vector<int> y;

    //variables
    int Length;
    int applex;
    int appley;
    int step;
    bool isAlive;
    bool FinishedFlags;

    //Initialize
    void init();
    void SetVariables();
    void initVariables();
    void initSnakePosition();

    //snake condition isAlive
    void Condition();
    void HitWall();
    void EatApple();
    void OverStep();
    void HitBody();
    void GenerateApple();

    void Distance(std::vector<float> *Input);
    int RandomPosition(std::string WidthOrHeight);
    void MoveTo();
    void ChangeDir(std::vector<char> Dir);
    void isFinished();
};
