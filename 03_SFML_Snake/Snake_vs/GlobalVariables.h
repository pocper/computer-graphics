#pragma once

//Genetic Algorithm property
#define POPULATION 500
#define Elitism_NUM 250
#define mutation 0.01f

//window property
#define TILE 50
// #define WIDTH 2560
// #define HEIGHT 1440
#define WIDTH 1920
#define HEIGHT 1080

#define SNAKE_WINDOW_H 500
#define SNAKE_WINDOW_W 500

#define Frame_Thickness 5
#define Weight_Thickness 1

//Text property
#define TextLeading 50
#define TextSize 30

#define UpperLeft_x (WIDTH - 3 * TILE - SNAKE_WINDOW_W)
#define UpperLeft_y (HEIGHT - SNAKE_WINDOW_H) / 2
#define LowerRight_x (UpperLeft_x + SNAKE_WINDOW_H)
#define LowerRight_y (UpperLeft_y + SNAKE_WINDOW_H)

#define Neuron_radius 10
#define Network_offset_x 200
#define Network_spacing_x 200
#define Network_spacing_y 40

//snake property
#define LENGTH_INIT 3
#define LIMIT_STEP 300

#define perBlock_x (SNAKE_WINDOW_W / TILE - 1) * TILE
#define perBlock_y (SNAKE_WINDOW_H / TILE - 1) * TILE

#define Sigmoid_Impossible -1