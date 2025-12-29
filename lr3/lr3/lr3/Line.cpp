#include "Line.h"
#include "symbol.h"
#include "winFunc.h"
#include <iostream>
#include <cstdlib>  // Добавлено для rand()
#include <ctime>    // Добавлено для time()
#include <Windows.h>

Line::Line(int positionX, int positionY, int length, double velocity, bool epilepsy, int csHeight,
    int explosionProbability, int minExplosionRadius, int maxExplosionRadius) {
    this->positionX = positionX;
    this->positionY = positionY;
    this->length = length;
    this->currentLength = length;
    this->velocity = 1000.0 / velocity;
    this->epilepsy = epilepsy;
    this->csHeight = csHeight;
    this->explosionProbability = explosionProbability;
    this->minExplosionRadius = minExplosionRadius;
    this->maxExplosionRadius = maxExplosionRadius;
    this->step = 0;
    this->finished = false;
}

void Line::update() {
    if (step < length) {
        positionY--;
    }
    else if (step < length + csHeight) {
        positionY--;
    }
    else {
        positionY--;
    }

    step++;

    if (step >= length + csHeight + length) {
        finished = true;
    }
}

void Line::draw() {
    symbol symb;

    for (int i = 0; i < currentLength && positionY - i >= 0; i++) {
        if (positionY - i < csHeight) {
            symb.printSymbol(positionX, positionY - i, epilepsy);
        }
    }
}

bool Line::isFinished() const {
    return finished;
}

bool Line::checkExplosion() {
    if (rand() % 1000 < explosionProbability) {
        return true;
    }
    return false;
}

int Line::getExplosionRadius() {
    return minExplosionRadius + rand() % (maxExplosionRadius - minExplosionRadius + 1);
}

void Line::decreaseLength() {
    if (currentLength > 0) {
        currentLength--;
    }
    if (currentLength == 0) {
        finished = true;
    }
}