#include "DVD.h"
#include "bgi/graphics.h"
#include <conio.h>
DVD::DVD(string _filename, int _x, int _y, int _w, int _h, int _v_x, int _v_y, int _window_width, int _window_height)
{
    x = _x;
    y = _y;
    w = _w;
    h = _h;
    v_x = _v_x;
    v_y = _v_y;
    window_width = _window_width;
    window_height = _window_height;
    filename = _filename;
}

void DVD::Condition()
{
    if ((x + w) > window_width || (x) < 0)
    {
        v_x *= -1;
    }

    if ((y + h + 15) > window_height || (y) < 0)
    {
        // if ((y + h + 20) > window_height)
        // {
        //     printf("error= x = %3d , y = %3d\n", x + w, y + h);
        //     getch();
        // }
        v_y *= -1;
        // getch();
    }
}

void DVD::Draw()
{
    readimagefile((const_cast<char *>(filename.c_str())), x, y, x + w, y + h);
}