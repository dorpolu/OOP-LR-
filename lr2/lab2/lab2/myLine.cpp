#include "myLine.h"
#include "symbol.h"

#ifndef define
#include "winFunc.h"
#include <iostream>
#include <stdlib.h>
#include <Windows.h>
#include <time.h>
#endif // !1

bool myLine::moveLine() {
    // Старая реализация для обратной совместимости
    symbol symb;
    // Первый цикл: линия появляется снизу
    while (positionY > csHeight - length) {
        symb.printSymbol(positionX, positionY, epilepsy);
        positionY--;
        Sleep((int)velocity);
    }
    // Второй цикл: линия движется вверх
    while (positionY >= 0) {
        symb.deleteSymbol(positionX, positionY + length);
        symb.printSymbol(positionX, positionY, epilepsy);
        positionY--;
        Sleep((int)velocity);
    }
    // Третий цикл: линия уходит за верхнюю границу
    while (positionY + length + 1 != 0) {
        symb.deleteSymbol(positionX, positionY + length);
        positionY--;
        Sleep((int)velocity);
    }
    return true;
}

bool myLine::update() {
    symbol symb;

    // Первая фаза: появление линии
    if (step < length) {
        int y = positionY - step;
        if (y >= 0) {
            symb.printSymbol(positionX, y, epilepsy);
        }
    }
    // Вторая фаза: движение линии
    else if (step < length + csHeight) {
        // Стираем хвост
        int tailPos = step - length;
        if (tailPos >= 0 && tailPos < csHeight) {
            symb.deleteSymbol(positionX, positionY - tailPos);
        }
        // Рисуем голову
        int headPos = step;
        if (headPos < csHeight) {
            symb.printSymbol(positionX, positionY - headPos, epilepsy);
        }
    }
    // Третья фаза: исчезновение
    else if (step < length + csHeight + length) {
        // Стираем оставшуюся часть
        int erasePos = step - length - csHeight;
        if (erasePos >= 0 && erasePos < length) {
            symb.deleteSymbol(positionX, positionY - (csHeight + erasePos));
        }
    }

    step++;
    return !isFinished();
}

bool myLine::isFinished() {
    return step >= length + csHeight + length;
}

myLine::myLine(int posX, int posY, int len, double vel, bool epi, int height) {
    this->positionX = posX;
    this->positionY = posY;
    this->length = len;
    this->velocity = 1000.0 / vel;
    this->epilepsy = epi;
    this->csHeight = height;
    this->step = 0;
}