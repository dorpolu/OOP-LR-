#pragma once
#include "Figure.h"

class Line : public Figure {
private:
    int length;
    double velocity;
    int positionX;
    int positionY;
    int csHeight;
    bool epilepsy;

    // Параметры взрыва
    int explosionProbability;
    int minExplosionRadius;
    int maxExplosionRadius;

    // Состояние линии
    int step;
    bool finished;
    int currentLength;

public:
    // Конструктор
    Line(int positionX, int positionY, int length, double velocity, bool epilepsy, int csHeight,
        int explosionProbability, int minExplosionRadius, int maxExplosionRadius);

    // Реализация методов Figure
    void update() override;
    void draw() override;
    bool isFinished() const override;

    // Дополнительные методы
    bool checkExplosion();
    int getExplosionRadius();
    void decreaseLength();
    int getX() const { return positionX; }
    int getY() const { return positionY; }
};