#include "symbol.h"
#pragma once

#ifndef define
#include "winFunc.h"
#include <iostream>
#include <stdlib.h>
#include <Windows.h>
#include <time.h>
#endif // !define

void symbol::printSymbol(int X, int Y, bool epilepsy) {
    winFunc functional;
    char symb = rand() % 94 + 33;
    functional.GotoXY(X, Y);
    functional.setColor(epilepsy);
    putc(symb, stdout);
}

void symbol::deleteSymbol(int X, int Y) {
    winFunc functional;
    functional.GotoXY(X, Y);
    functional.setColor(0);   // черный цвет
    putc(' ', stdout);
}