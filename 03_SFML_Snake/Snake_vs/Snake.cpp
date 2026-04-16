#include "Snake.h"

Snake::Snake()
{
    // this->init();
}

Snake::~Snake()
{
    x.clear();
    y.clear();
}

void Snake::init()
{
    this->SetVariables();
    this->initVariables();
    this->initSnakePosition();
    this->GenerateApple();
}

void Snake::SetVariables()
{
    this->x.clear();
    this->y.clear();
    this->x.resize(LENGTH_INIT);
    this->y.resize(LENGTH_INIT);
}

void Snake::initVariables()
{
    this->step = 0;
    this->Length = LENGTH_INIT;
    this->isAlive = true;
    this->FinishedFlags = false;
    this->dx = 0;
    this->dy = 0;
}

//TODO need to optimize
void Snake::initSnakePosition()
{
    this->x.front() = this->RandomPosition("Width");
    this->y.front() = this->RandomPosition("Height");

    int tempx = 0, tempy = 0;

    switch (rand() % 4)
    {
    case 0:
        tempy = -1;
        break;
    case 1:
        tempx = -1;
        break;
    case 2:
        tempy = 1;
        break;
    case 3:
        tempx = 1;
        break;
    }

    for (int i = 1; i < Length; i++)
    {
        x.at(i) = x.at(i - 1) + tempx * TILE;
        y.at(i) = y.at(i - 1) + tempy * TILE;
    }

    if ((tempx == -1 && x.back() < UpperLeft_x) ||
        (tempx == 1 && x.back() >= LowerRight_x) ||
        (tempy == -1 && y.back() < UpperLeft_y) ||
        (tempy == 1 && y.back() >= LowerRight_y))
    {
        initSnakePosition();
    }
}

int Snake::RandomPosition(std::string WidthOrHeight)
{
    srand(time(NULL));
    if (WidthOrHeight == "Width")
        return rand() % perBlock_x + UpperLeft_x;
    else if (WidthOrHeight == "Height")
        return rand() % perBlock_y + UpperLeft_y;
    else
        return 0;
}

//TODO it stuck too long or in the loop to much????
//ERROR must to optimize
void Snake::GenerateApple()
{
    //Detect whether apple generate on snake body or not
    applex = RandomPosition("Width");
    appley = RandomPosition("Height");

    for (int i = 0; i < this->Length; i++)
    {
        if (x.at(i) == applex &&
            y.at(i) == appley)
        {
            GenerateApple();
            break;
        }
    }
}

//TODO strict that snake can't move backwards
void Snake::MoveTo()
{
    //delay_counter++;
    if ((dx + dy) != 0)
    {
        std::rotate(x.begin(), x.end() - 1, x.end());
        std::rotate(y.begin(), y.end() - 1, y.end());

        x.front() = x.at(1) + dx * TILE;
        y.front() = y.at(1) + dy * TILE;

        step++;
        //delay_counter = 0;

        Condition();
    }
}

void Snake::ChangeDir(std::vector<char> Dir)
{
    for (int i = 0; i < 2; i++)
    {
        //TODO Dir two are same sometimes
        switch (Dir.at(i))
        {
        case 'W':
            dx = 0;
            dy = -1;
            break;

        case 'A':
            dx = -1;
            dy = 0;
            break;

        case 'S':
            dx = 0;
            dy = 1;
            break;

        case 'D':
            dx = 1;
            dy = 0;
            break;
        };
        if (!((x.at(1) == (x.front() + dx * TILE) && y.at(1) == (y.front() + dy * TILE)) ||
              (x.at(2) == (x.front() + dx * TILE) && y.at(2) == (y.front() + dy * TILE))))
            break;
    }
}

void Snake::Condition()
{
    this->HitWall();
    this->EatApple();
    this->OverStep();
    this->HitBody();
    this->isFinished();

    if (!isAlive)
        dx = dy = 0;
}

void Snake::HitWall()
{
    //hit the wall
    if (
        (x.front() + TILE) > LowerRight_x ||
        (y.front() + TILE) > LowerRight_y ||
        x.front() < UpperLeft_x ||
        y.front() < UpperLeft_y)
    {
        isAlive = false;
    }
}

void Snake::EatApple()
{
    //eat apple
    if (x.front() == applex && y.front() == appley)
    {
        x.push_back(x.back() + dx * TILE);
        y.push_back(y.back() + dy * TILE);

        GenerateApple();
        Length++;
        step = 0;
    }
}

void Snake::OverStep()
{
    //over step
    if ((LIMIT_STEP - step) < 0)
    {
        isAlive = false;
    }
}

void Snake::HitBody()
{
    //check head whether hit body
    for (int i = 1; i < Length; i++)
    {
        if (x.at(i) == x.front() && y.at(i) == y.front())
        {
            isAlive = false;
            break;
        }
    }
}

void Snake::isFinished()
{
    if (Length == (SNAKE_WINDOW_H / TILE) * (SNAKE_WINDOW_H / TILE) - LENGTH_INIT)
        FinishedFlags = true;
}

void Snake::Distance(std::vector<float> *Input)
{
    //x-axis right is positive
    //y-axis down is positive
    //bevel will be x*y = positive or not
    std::fill(Input->begin(), Input->end(), -1);
    // //Manhattan distance

    int DeltaX, DeltaY;
    float Distance;

    //first set (0~7) is Distance to food
    // DeltaX = applex - x.front();
    // DeltaY = appley - y.front();
    // Distance = hypotf(DeltaX, DeltaY);
    // Input->at(0) = (DeltaX == 0 && DeltaY < 0) ? static_cast<float>(DeltaY) / SNAKE_WINDOW_H : Sigmoid_Impossible;
    // Input->at(4) = (DeltaX == 0 && DeltaY > 0) ? static_cast<float>(DeltaY) / SNAKE_WINDOW_H : Sigmoid_Impossible;
    // Input->at(2) = (DeltaX < 0 && DeltaY == 0) ? static_cast<float>(DeltaX) / SNAKE_WINDOW_W : Sigmoid_Impossible;
    // Input->at(6) = (DeltaX > 0 && DeltaY == 0) ? static_cast<float>(DeltaX) / SNAKE_WINDOW_W : Sigmoid_Impossible;
    // Input->at(7) = (DeltaX > 0 && DeltaY < 0) ? Distance / Hypotenuse : Sigmoid_Impossible;
    // Input->at(3) = (DeltaX < 0 && DeltaY > 0) ? Distance / Hypotenuse : Sigmoid_Impossible;
    // Input->at(5) = (DeltaX > 0 && DeltaY > 0) ? Distance / Hypotenuse : Sigmoid_Impossible;
    // Input->at(1) = (DeltaX < 0 && DeltaY < 0) ? Distance / Hypotenuse : Sigmoid_Impossible;

    //first set (0~7) is there any apple
    DeltaX = applex - x.front();
    DeltaY = appley - y.front();

    if (DeltaX == 0)
    {
        if (DeltaY < 0)
            Input->at(0) = 1;
        if (DeltaY > 0)
            Input->at(4) = 1;
    }
    if (DeltaY == 0)
    {
        if (DeltaX < 0)
            Input->at(2) = 1;
        if (DeltaX > 0)
            Input->at(6) = 1;
    }

    if (DeltaX > 0 && DeltaY < 0)
        Input->at(7) = 1;

    if (DeltaX < 0 && DeltaY > 0)
        Input->at(3) = 1;

    if (DeltaX > 0 && DeltaY > 0)
        Input->at(5) = 1;

    if (DeltaX < 0 && DeltaY < 0)
        Input->at(1) = 1;

    // Input->at(0) = (DeltaX == 0 && DeltaY < 0) ? static_cast<float>(DeltaY) / SNAKE_WINDOW_H : Sigmoid_Impossible;
    // Input->at(4) = (DeltaX == 0 && DeltaY > 0) ? static_cast<float>(DeltaY) / SNAKE_WINDOW_H : Sigmoid_Impossible;
    // Input->at(2) = (DeltaX < 0 && DeltaY == 0) ? static_cast<float>(DeltaX) / SNAKE_WINDOW_W : Sigmoid_Impossible;
    // Input->at(6) = (DeltaX > 0 && DeltaY == 0) ? static_cast<float>(DeltaX) / SNAKE_WINDOW_W : Sigmoid_Impossible;
    // Input->at(7) = (DeltaX > 0 && DeltaY < 0) ? Distance / Hypotenuse : Sigmoid_Impossible;
    // Input->at(3) = (DeltaX < 0 && DeltaY > 0) ? Distance / Hypotenuse : Sigmoid_Impossible;
    // Input->at(5) = (DeltaX > 0 && DeltaY > 0) ? Distance / Hypotenuse : Sigmoid_Impossible;
    // Input->at(1) = (DeltaX < 0 && DeltaY < 0) ? Distance / Hypotenuse : Sigmoid_Impossible;

    //second set (8~15) is Distance to its body
    for (int i = 1; i < Length; i++)
    {
        if (x.at(i) == x.front())
        {
            if (y.at(i) < y.front())
                Input->at(8) = 1;
            if (y.at(i) > y.front())
                Input->at(12) = 1;
        }

        if (y.at(i) == y.front())
        {
            if (x.at(i) < x.front())
                Input->at(10) = 1;
            if (x.at(i) > x.front())
                Input->at(14) = 1;
        }

        DeltaX = x.at(i) - x.front();
        DeltaY = y.at(i) - y.front();

        if (-DeltaX == DeltaY)
            Input->at(9) = 1;

        if (-DeltaX == -DeltaY)
            Input->at(11) = 1;

        if (DeltaX == -DeltaY)
            Input->at(13) = 1;

        if (DeltaX == DeltaY)
            Input->at(15) = 1;
    }

    // DeltaX = x.back() - x.front();
    // DeltaY = y.back() - y.front();
    // Distance = hypotf(DeltaX, DeltaY);
    // Input->at(8) = (DeltaX == 0 && DeltaY < 0) ? static_cast<float>(DeltaY) / SNAKE_WINDOW_H : Sigmoid_Impossible;
    // Input->at(12) = (DeltaX == 0 && DeltaY > 0) ? static_cast<float>(DeltaY) / SNAKE_WINDOW_H : Sigmoid_Impossible;
    // Input->at(10) = (DeltaX < 0 && DeltaY == 0) ? static_cast<float>(DeltaX) / SNAKE_WINDOW_W : Sigmoid_Impossible;
    // Input->at(14) = (DeltaX > 0 && DeltaY == 0) ? static_cast<float>(DeltaX) / SNAKE_WINDOW_W : Sigmoid_Impossible;
    // Input->at(15) = (DeltaX > 0 && DeltaY < 0) ? Distance / Hypotenuse : Sigmoid_Impossible;
    // Input->at(11) = (DeltaX < 0 && DeltaY > 0) ? Distance / Hypotenuse : Sigmoid_Impossible;
    // Input->at(13) = (DeltaX > 0 && DeltaY > 0) ? Distance / Hypotenuse : Sigmoid_Impossible;
    // Input->at(9) = (DeltaX < 0 && DeltaY < 0) ? Distance / Hypotenuse : Sigmoid_Impossible;

    //third set (16~23) is Distance to wall
    int DistanceToLeftWall = abs(UpperLeft_x - x.front());
    int DistanceToTopWall = abs(UpperLeft_y - y.front());
    int DistanceToRightWall = abs(LowerRight_x - x.front());
    int DistanceToDownWall = abs(LowerRight_y - y.front());

    Input->at(16) = static_cast<float>(DistanceToTopWall) / SNAKE_WINDOW_H;
    Input->at(20) = static_cast<float>(DistanceToDownWall) / SNAKE_WINDOW_H;
    Input->at(18) = static_cast<float>(DistanceToLeftWall) / SNAKE_WINDOW_W;
    Input->at(22) = static_cast<float>(DistanceToRightWall) / SNAKE_WINDOW_W;

    Distance = (DistanceToRightWall > DistanceToTopWall) ? 2 * DistanceToTopWall : 2 * DistanceToRightWall;
    Input->at(23) = static_cast<float>(Distance) / (SNAKE_WINDOW_W * SNAKE_WINDOW_H);

    Distance = (DistanceToRightWall > DistanceToDownWall) ? 2 * DistanceToDownWall : 2 * DistanceToRightWall;
    Input->at(21) = static_cast<float>(Distance) / (SNAKE_WINDOW_W * SNAKE_WINDOW_H);

    Distance = (DistanceToLeftWall > DistanceToDownWall) ? 2 * DistanceToDownWall : 2 * DistanceToLeftWall;
    Input->at(19) = static_cast<float>(Distance) / (SNAKE_WINDOW_W * SNAKE_WINDOW_H);

    Distance = (DistanceToLeftWall > DistanceToTopWall) ? 2 * DistanceToTopWall : 2 * DistanceToLeftWall;
    Input->at(17) = static_cast<float>(Distance) / (SNAKE_WINDOW_W * SNAKE_WINDOW_H);
}