#pragma once
class winFunc
{
private:
    int csWidth;
    int csHeight;
public:
    struct cs {
        int width;
        int height;
    };

    void setConsoleSize();
    bool changeCursor();
    void cleanConsole();
    void GotoXY(int X, int Y);
    void setColor(bool epilepsy);
    void setColor(int color);
    int getCsWidth();
    int getCsHeight();
};