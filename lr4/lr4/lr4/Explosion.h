#pragma once
#include "Figure.h"
#include "ArrayList.h"

class Explosion : public Figure {
private:
    int centerX;
    int centerY;
    int radius;
    int maxRadius;
    int step;
    bool finished;

public:
    Explosion(int centerX, int centerY, int maxRadius);

    void update() override;
    void draw() override;
    bool isFinished() const override { return finished; }
};