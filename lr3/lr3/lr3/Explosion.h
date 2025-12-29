#pragma once
#include "Figure.h"
#include <vector>
#include <utility>

class Explosion : public Figure {
private:
    int centerX;
    int centerY;
    int radius;
    int maxRadius;
    double speed;
    int step;
    bool finished;

    std::vector<std::pair<int, int>> explosionPoints;

public:
    Explosion(int centerX, int centerY, int maxRadius);
    ~Explosion() = default;

    void update() override;
    void draw() override;
    bool isFinished() const override { return finished; }  // Добавлено const

    // Вспомогательные методы
    void calculatePoints();
};