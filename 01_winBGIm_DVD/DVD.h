#include <string>
using std::string;
class DVD
{
public:
    int x;
    int y;
    int w;
    int h;
    int v_x;
    int v_y;
    int window_width;
    int window_height;
    string filename;
    DVD(string _filename, int _x, int _y, int _w, int _h, int _v_x, int _v_y, int _window_width, int _window_height);
    void Condition();
    void Draw();
};