#include <stdio.h>
#include "bgi/graphics.h"
#include "DVD.h"

int main()
{

    initwindow(800, 640, "DVD_player");
    int width, height;
    width = getwindowwidth();
    height = getwindowheight();
    DVD dvd("DVD.gif", 0, 0, 177, 90, 5, 5, width, height);
    setactivepage(0);
    setvisualpage(1);
    setcolor(1);
    swapbuffers();

    while (1)
    {
        cleardevice();
        dvd.Condition();
        dvd.x += dvd.v_x;
        dvd.y += dvd.v_y;
        dvd.Draw();
        swapbuffers();
        delay(16);
    }
}