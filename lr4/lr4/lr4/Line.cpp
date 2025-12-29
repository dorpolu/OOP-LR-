#include "Line.h"
#include "symbol.h"
#include "winFunc.h"
#include <cstdlib>
#include <ctime>

Line::Line(int positionX, int positionY, int length, double velocity, bool epilepsy, int csHeight,
    int explosionProbability, int minExplosionRadius, int maxExplosionRadius)
    : positionX(positionX), positionY(positionY), length(length), velocity(velocity),
    epilepsy(epilepsy), csHeight(csHeight), explosionProbability(explosionProbability),
    minExplosionRadius(minExplosionRadius), maxExplosionRadius(maxExplosionRadius),
    step(0), finished(false), currentLength(length) {}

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