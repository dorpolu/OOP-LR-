#pragma once
#include <cstdlib>  // Добавлено для rand()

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

    int getRandomColor() {
        return rand() % 15 + 1;
    }

    void setConsoleSize();
    bool changeCursor();
    void cleanConsole();
    void GotoXY(int X, int Y);
    void setColor(bool epilepsy);
    void setColor(int color);
    int getCsWidth();
    int getCsHeight();
};