#include "winFunc.h"
#ifndef define
#include <iostream>
#include <stdlib.h>
#include <Windows.h>
#include <time.h>
using namespace std;
#endif // !define

void winFunc::setConsoleSize() {
    CONSOLE_SCREEN_BUFFER_INFO csbi;

    cs tmp;
    HANDLE hStdOut = GetStdHandle(STD_OUTPUT_HANDLE);
    GetConsoleScreenBufferInfo(hStdOut, &csbi);
    tmp.width = csbi.srWindow.Right - csbi.srWindow.Left + 1;
    tmp.height = csbi.srWindow.Bottom - csbi.srWindow.Top + 1;
    this->csWidth = tmp.width;
    this->csHeight = tmp.height;
}

int winFunc::getCsWidth() {
    return this->csWidth;
}

int winFunc::getCsHeight() {
    return this->csHeight;
}

bool winFunc::changeCursor() {
    CONSOLE_CURSOR_INFO cci;
    HANDLE hStdOut;
    hStdOut = GetStdHandle(STD_OUTPUT_HANDLE);
    if (hStdOut == INVALID_HANDLE_VALUE)
        return FALSE;
    if (!GetConsoleCursorInfo(hStdOut, &cci))
        return FALSE;
    cci.bVisible = false;
    if (!SetConsoleCursorInfo(hStdOut, &cci))
        return FALSE;
    return TRUE;
}

void winFunc::cleanConsole() {
    COORD topLeft = { 0, 0 };
    HANDLE console = GetStdHandle(STD_OUTPUT_HANDLE);
    CONSOLE_SCREEN_BUFFER_INFO screen;
    DWORD written;

    GetConsoleScreenBufferInfo(console, &screen);
    FillConsoleOutputCharacterA(
        console, ' ', screen.dwSize.X * screen.dwSize.Y, topLeft, &written
    );
    FillConsoleOutputAttribute(
        console, FOREGROUND_GREEN | FOREGROUND_RED | FOREGROUND_BLUE,
        screen.dwSize.X * screen.dwSize.Y, topLeft, &written
    );
    SetConsoleCursorPosition(console, topLeft);
}

void winFunc::GotoXY(int x, int y) {
    COORD coord;
    coord.X = x;
    coord.Y = y;	// x = width; y = height
    HANDLE hStdOut = GetStdHandle(STD_OUTPUT_HANDLE);
    SetConsoleCursorPosition(hStdOut, coord);
}

void winFunc::setColor(bool epilepsy) {
    HANDLE hStdOut = GetStdHandle(STD_OUTPUT_HANDLE);
    if (epilepsy) {
        SetConsoleTextAttribute(hStdOut, (WORD)(rand() % 15 + 1));
    }
    else {
        SetConsoleTextAttribute(hStdOut, (WORD)(10));
    }
}

void winFunc::setColor(int color) {
    HANDLE hStdOut = GetStdHandle(STD_OUTPUT_HANDLE);
    SetConsoleTextAttribute(hStdOut, (WORD)(color));
}