class Snake
{
public:
    int length;
    int Length_Init;
    int *x = (int *)malloc(length * sizeof(int));
    int *y = (int *)malloc(length * sizeof(int));
    int dx = 0;
    int dy = 0;
    int tile;
    int window_width;
    int window_height;
    int snake_windowW;
    int snake_windowH;
    int live = 1;

    int applex;
    int appley;
    int LIMIT_STEP;

    double DistanceToFood;

    int left_top_x;
    int left_top_y;
    int right_bottom_x;
    int right_bottom_y;

    int step;
    char Continue = 1;

    Snake(int _tile, int _window_width, int _window_height, int _snake_windowW, int snake_windowH, int _Length_Init, int _LIMIT_STEP);
    void Graphic(int offset);
    void Keyboard();
    void Condition();
    void appleGenerate();
    void Move(char mode, int output_num, float Direction[]);
    void test();
    int Random_Pos(char HL);
    void Distance(double *Input_ADDR);
    void ScoreBoard(int left, int top, int offset);
    void Initialize();
    int CloseWindow();

private:
    int HighestScore = 0;
};