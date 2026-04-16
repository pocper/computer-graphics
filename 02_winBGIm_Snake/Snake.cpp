#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <math.h>
#include <conio.h>
#include "Snake.h"
#include "bgi/graphics.h"

#define KEY_W 119
#define KEY_A 97
#define KEY_S 115
#define KEY_D 100
#define QUIT 113

#define Sigmoid_Impossible -5
#define Slope_VerticalORHorizontal 100

Snake::Snake(int _tile, int _window_width, int _window_height, int _snake_windowW, int _snake_windowH, int _Length_Init, int _LIMIT_STEP)
{
    initwindow(_window_width, _window_height, "Greedy Snake");
    setactivepage(0);
    setvisualpage(1);

    tile = _tile;
    window_width = _window_width;
    window_height = _window_height;
    snake_windowW = _snake_windowW;
    snake_windowH = _snake_windowH;

    Length_Init = _Length_Init;

    left_top_x = (window_width - 3 * tile - snake_windowW);
    left_top_y = (window_height - snake_windowH) / 2;
    right_bottom_x = left_top_x + snake_windowW;
    right_bottom_y = left_top_y + snake_windowH;

    LIMIT_STEP = _LIMIT_STEP;
    srand(time(NULL));

    Initialize();
}

void Snake::Condition()
{
    printf("step=%d\n", step);
    //boundary detect
    if (
        (x[length - 1] + tile) >= right_bottom_x ||
        (y[length - 1] + tile) >= right_bottom_y ||
        x[length - 1] <= left_top_x ||
        y[length - 1] <= left_top_y)
    {
        // printf("snake.x = %d, snake.y = %d\n", x[length - 1], y[length - 1]);
        // printf("width=%d height=%d\n", window_width, window_height);
        live = 0;
        x[0] = Random_Pos('W');
        y[0] = Random_Pos('H');
    }
    //hit apple
    else if (
        (x[length - 1] + tile) == applex && y[length - 1] == appley && dx == 1 ||
        (x[length - 1] - tile) == applex && y[length - 1] == appley && dx == -1 ||
        x[length - 1] == applex && (y[length - 1] + tile) == appley && dy == 1 ||
        x[length - 1] == applex && (y[length - 1] - tile) == appley && dy == -1)
    {
        // printf("in else if\n");
        // printf("apple has eaten\n");
        length++;
        x = (int *)realloc(x, sizeof(int) * length);
        y = (int *)realloc(y, sizeof(int) * length);
        x[length - 1] = x[length - 2] + dx * tile;
        y[length - 1] = y[length - 2] + dy * tile;

        appleGenerate();
    }
    else if ((LIMIT_STEP - step) < 0)
    {
        live = 0;
    }
    else if (length == (snake_windowW / tile) * (snake_windowH / tile) - Length_Init)
    {
        live = 2;
    }
    else
    {
        live = 1;
    }
    for (int i = 0; i < length - 1; i++)
    {
        if (x[length - 1] == x[i] && y[length - 1] == y[i])
        {
            live = 0;
        }
    }
}

void Snake::Move(char mode, int output_num, float Direction[])
//mode 'k' is user control
//mode 'C' is computer control
{
    int temp;
    float Tend_Dir = 0;
    // for (int i = 0; i < output_num; i++)
    // {
    //     printf("Direction[%d]=%d\n", i, Direction[i]);
    // }
    // printf("\n");

    if (mode == 'K')
    {
        Keyboard();
        delay(25);
    }
    else if (mode == 'C')
    {
        for (int i = 0; i < output_num; i++)
        {
            //check out dirrection is that wrong
            printf("Direction[%d]=%lf\n", i, Direction[i]);

            if (Direction[i] > Tend_Dir)
            {
                temp = i;
                Tend_Dir = Direction[i];
            }
        }
        printf("\n");

        if (temp == 0) //Up
        {
            // printf("UP\n");
            dx = 0;
            dy = -1;
        }
        else if (temp == 1) //Left
        {
            // printf("Left\n");
            dx = -1;
            dy = 0;
        }
        else if (temp == 2) //Down
        {
            // printf("Down\n");
            dx = 0;
            dy = 1;
        }
        else if (temp == 3) //Right
        {
            // printf("Right\n");
            dx = 1;
            dy = 0;
        }
        step++;
        // delay(500);
    }
    Condition();
    
    if (dx != 0 || dy != 0)
    {
        for (int i = 0; i < length; i++)
        {
            if (i == length - 1)
            {
                x[i] += dx * tile;
                y[i] += dy * tile;
            }
            else
            {
                x[i] = x[i + 1];
                y[i] = y[i + 1];
            }
        }
    }
}

int Snake::Random_Pos(char WH)
{
    if (WH == 'W')
    {
        return (round((double)rand() / (RAND_MAX + 1.0) * ((snake_windowW / tile) - 1)) * tile + left_top_x);
    }
    else if (WH == 'H')
    {
        return (round((double)rand() / (RAND_MAX + 1.0) * ((snake_windowH / tile) - 1)) * tile + left_top_y);
    }
    else
    {
        return 0;
    }
}

void Snake::appleGenerate()
{
    applex = Random_Pos('W');
    appley = Random_Pos('H');

    for (int i = 0; i < length; i++)
    {
        while (x[i] == applex)
        {
            applex = Random_Pos('W');
        }

        while (y[i] == appley)
        {
            appley = Random_Pos('H');
        }
    }

    // printf("applex = %d, appley = %d\n", applex, appley);
}

void Snake::Graphic(int offset)
{
    rectangle(left_top_x, left_top_y, right_bottom_x, right_bottom_y);

    setlinestyle(0, 0, 0);

    //snake
    int poly[8], tempx, tempy;
    for (int i = 0; i < length; i++)
    {
        if (i == length - 1)
        {
            setcolor(COLOR(65, 105, 225));
            setfillstyle(SOLID_FILL, COLOR(65, 105, 225));
        }
        else
        {
            // setcolor(COLOR(176, 224, 230));
            setcolor(COLOR(255, 255, 255));
            setfillstyle(SOLID_FILL, COLOR(255, 255, 255));
        }
        tempx = x[i];
        tempy = y[i];
        poly[0] = tempx + offset;
        poly[1] = tempy + offset;
        poly[2] = tempx + tile - 2 * offset;
        poly[3] = tempy + offset;
        poly[4] = tempx + tile - 2 * offset;
        poly[5] = tempy + tile - 2 * offset;
        poly[6] = tempx + offset;
        poly[7] = tempy + tile - 2 * offset;
        fillpoly(4, poly);
    }

    //apple
    setcolor(COLOR(227, 23, 13));
    setfillstyle(SOLID_FILL, COLOR(227, 23, 13));
    tempx = applex, tempy = appley;
    poly[0] = tempx + offset;
    poly[1] = tempy + offset;
    poly[2] = tempx + tile - 2 * offset;
    poly[3] = tempy + offset;
    poly[4] = tempx + tile - 2 * offset;
    poly[5] = tempy + tile - 2 * offset;
    poly[6] = tempx + offset;
    poly[7] = tempy + tile - 2 * offset;
    fillpoly(4, poly);
}

void Snake::ScoreBoard(int left, int top, int offset)
{
    char str[20];
    int score = length - 3;

    if (score > HighestScore)
    {
        HighestScore = score;
    }

    setcolor(15);
    sprintf(str, "SCORE: %2d", score);
    outtextxy(left, top, str);

    sprintf(str, "HIGHEST SCORE: %2d", HighestScore);
    outtextxy(left, top + offset, str);
}

void Snake::Keyboard()
{
    static char c;
    static char temp;

    if (kbhit())
    {
        c = getch();
        // printf("%c %d\n", c, c);
    }

    if (c != temp && c != '\0')
    {
        temp = c;

        switch (c)
        {
        case KEY_UP:
        case KEY_W:
            dx = 0;
            dy = -1;
            break;

        case KEY_LEFT:
        case KEY_A:
            dx = -1;
            dy = 0;
            break;

        case KEY_DOWN:
        case KEY_S:
            dx = 0;
            dy = 1;
            break;

        case KEY_RIGHT:
        case KEY_D:
            dx = 1;
            dy = 0;
            break;

        default:
            dx = 0;
            dy = 0;
            break;
        };
    }
}

int Snake::CloseWindow()
{
    if (kbhit())
    {
        if (getch() == QUIT)
        {
            Continue = 0;
        }
        return Continue;
    }
    return 2;
}

void Snake::Distance(double *Input_ADDR) //error
{
    //count first layer
    //first  set( 0~ 7) is distance to food
    //second set( 8~15) is distance to its tails
    //third  set(16~23) is distance to wall

    //eight direction
    //up=0 left=2 down=4 right=6

    int deltax, deltay;
    double distance;
    double hypotenuse = sqrt(pow(snake_windowH, 2) + pow(snake_windowW, 2));
    // printf("hypotenuse=%lf\n", hypotenuse);
    //first set
    //first  set( 0~ 7) is distance to food
    deltax = applex - x[length - 1];
    deltay = appley - y[length - 1];

    distance = sqrt(pow(deltax, 2) + pow(deltay, 2));
    DistanceToFood = distance;

    // printf("first set\n");
    // printf("deltax=%d deltay=%d\n", deltax, deltay);
    // printf("slope=%lf\n", slope);
    // printf("distance=%lf\n\n", distance);
    Input_ADDR[0] = (deltay < 0) ? (double)-deltay / snake_windowH : Sigmoid_Impossible;
    Input_ADDR[4] = (deltay > 0) ? (double)deltay / snake_windowH : Sigmoid_Impossible;
    Input_ADDR[2] = (deltax < 0) ? (double)-deltax / snake_windowW : Sigmoid_Impossible;
    Input_ADDR[6] = (deltax > 0) ? (double)deltax / snake_windowW : Sigmoid_Impossible;

    Input_ADDR[7] = (deltax > 0 && deltay < 0) ? distance / hypotenuse : Sigmoid_Impossible;
    Input_ADDR[3] = (deltax < 0 && deltay > 0) ? distance / hypotenuse : Sigmoid_Impossible;
    Input_ADDR[5] = (deltax > 0 && deltay > 0) ? distance / hypotenuse : Sigmoid_Impossible;
    Input_ADDR[1] = (deltax < 0 && deltay < 0) ? distance / hypotenuse : Sigmoid_Impossible;

    //second set
    //second set( 8~15) is distance to its tails
    // printf("test in 2\n");
    // printf("x[0]=%d y[0]=%d\n", x[0], y[0]);
    // printf("x[]=%d y[]=%d\n", x[length - 1], y[length - 1]);

    deltax = x[0] - x[length - 1];
    deltay = y[0] - y[length - 1];
    distance = sqrt(pow(deltax, 2) + pow(deltay, 2));

    // printf("second set\n");
    // printf("deltax=%d deltay=%d\n", deltax, deltay);
    // printf("slope=%lf\n", slope);
    // printf("distance=%lf\n\n", distance);

    Input_ADDR[8] = (deltay < 0) ? (double)-deltay / snake_windowH : Sigmoid_Impossible;
    Input_ADDR[12] = (deltay > 0) ? (double)deltay / snake_windowH : Sigmoid_Impossible;
    Input_ADDR[10] = (deltax < 0) ? (double)-deltax / snake_windowW : Sigmoid_Impossible;
    Input_ADDR[14] = (deltax > 0) ? (double)deltax / snake_windowW : Sigmoid_Impossible;

    Input_ADDR[15] = (deltax > 0 && deltay < 0) ? distance / hypotenuse : Sigmoid_Impossible;
    Input_ADDR[11] = (deltax < 0 && deltay > 0) ? distance / hypotenuse : Sigmoid_Impossible;
    Input_ADDR[13] = (deltax > 0 && deltay > 0) ? distance / hypotenuse : Sigmoid_Impossible;
    Input_ADDR[9] = (deltax < 0 && deltay < 0) ? distance / hypotenuse : Sigmoid_Impossible;

    //third set
    //third  set(16~23) is distance to wall
    // printf("test in 3\n");
    // printf("third set\n");
    int Distance_x_To_Left = abs(x[length - 1] - left_top_x);
    int Distance_y_To_Left = abs(y[length - 1] - left_top_y);
    int Distance_x_To_Right = abs(x[length - 1] - right_bottom_x);
    int Distance_y_To_Right = abs(y[length - 1] - right_bottom_y);

    Input_ADDR[16] = (double)Distance_y_To_Left / snake_windowH;
    Input_ADDR[20] = (double)Distance_y_To_Right / snake_windowH;
    Input_ADDR[18] = (double)Distance_x_To_Left / snake_windowW;
    Input_ADDR[22] = (double)Distance_x_To_Right / snake_windowW;

    distance = (abs(Distance_y_To_Left) > abs(Distance_x_To_Right)) ? sqrt(2 * pow(Distance_y_To_Left, 2)) : sqrt(2 * pow(Distance_x_To_Right, 2));
    Input_ADDR[23] = distance / snake_windowH;

    distance = (abs(Distance_y_To_Right) > abs(Distance_x_To_Right)) ? sqrt(2 * pow(Distance_y_To_Right, 2)) : sqrt(2 * pow(Distance_x_To_Right, 2));
    Input_ADDR[21] = distance / snake_windowH;

    distance = (abs(Distance_y_To_Right) > abs(Distance_x_To_Left)) ? sqrt(2 * pow(Distance_y_To_Right, 2)) : sqrt(2 * pow(Distance_x_To_Left, 2));
    Input_ADDR[19] = distance / snake_windowW;

    distance = (abs(Distance_y_To_Left) > abs(Distance_x_To_Left)) ? sqrt(2 * pow(Distance_y_To_Left, 2)) : sqrt(2 * pow(Distance_x_To_Left, 2));
    Input_ADDR[17] = distance / snake_windowW;

    // for (int i = 0; i < 24; i++)
    // {
    //     printf("%2d)%.3lf\n", i, Input_ADDR[i]);
    // }
    // printf("\n");
    // delay(2000);
}

void Snake::Initialize()
{
    step = 0;
    length = 3;
    live = 1;
    dx = 0;
    dy = 0;

    x[0] = Random_Pos('W');
    y[0] = Random_Pos('H');

    //up=0 left=1 down=2 right=3
    char dir;

    do
    {
        dir = rand() % 4;

        if (dir == 0)
        {
            for (int i = 0; i < length - 1; i++)
            {
                x[i + 1] = x[i];
                y[i + 1] = y[i] - tile;
            }
        }
        else if (dir == 1)
        {
            for (int i = 0; i < length - 1; i++)
            {
                x[i + 1] = x[i] - tile;
                y[i + 1] = y[i];
            }
        }
        else if (dir == 2)
        {
            for (int i = 0; i < length - 1; i++)
            {
                x[i + 1] = x[i];
                y[i + 1] = y[i] + tile;
            }
        }
        else if (dir == 3)
        {
            for (int i = 0; i < length - 1; i++)
            {
                x[i + 1] = x[i] + tile;
                y[i + 1] = y[i];
            }
        }
        Condition();
    } while (live == 0);

    appleGenerate();
}