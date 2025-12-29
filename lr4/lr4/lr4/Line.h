#pragma once
#include "Figure.h"

class Line : public Figure {
private:
    int positionX;
    int positionY;
    int length;
    double velocity;
    bool epilepsy;
    int csHeight;

    int explosionProbability;
    int minExplosionRadius;
    int maxExplosionRadius;

    int step;
    bool finished;
    int currentLength;

public:
    Line(int positionX, int positionY, int length, double velocity, bool epilepsy, int csHeight,
        int explosionProbability, int minExplosionRadius, int maxExplosionRadius);

    void update() override;
    void draw() override;
    bool isFinished() const override;

    bool checkExplosion();
    int getExplosionRadius();
    void decreaseLength();

    int getX() const { return positionX; }
    int getY() const { return positionY; }
};