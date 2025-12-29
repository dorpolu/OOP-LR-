#include "Explosion.h"
#include "winFunc.h"
#include <cstdlib>
#include <ctime>
#include <cmath>

Explosion::Explosion(int centerX, int centerY, int maxRadius) {
    this->centerX = centerX;
    this->centerY = centerY;
    this->maxRadius = maxRadius;
    this->radius = 1;
    this->step = 0;
    this->finished = false;
}

void Explosion::update() {
    step++;
    if (step >= 10) {
        step = 0;
        radius++;

        if (radius > maxRadius) {
            finished = true;
        }
    }
}

void Explosion::draw() {
    winFunc wf;

    // Простая форма взрыва - крест
    for (int r = 1; r <= radius; r++) {
        // Горизонтальная линия
        for (int x = centerX - r; x <= centerX + r; x++) {
            if (x >= 0 && x < 80 && centerY >= 0 && centerY < 25) {
                wf.GotoXY(x, centerY);
                wf.setColor(rand() % 15 + 1);
                putc('*', stdout);
            }
        }

        // Вертикальная линия
        for (int y = centerY - r; y <= centerY + r; y++) {
            if (centerX >= 0 && centerX < 80 && y >= 0 && y < 25) {
                wf.GotoXY(centerX, y);
                wf.setColor(rand() % 15 + 1);
                putc('*', stdout);
            }
        }
    }
}