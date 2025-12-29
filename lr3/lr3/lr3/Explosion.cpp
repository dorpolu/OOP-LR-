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
    this->speed = 2.0;
    this->step = 0;
    this->finished = false;
}

void Explosion::update() {
    // Взрыв расширяется со скоростью 2 символа в секунду
    // При обновлении 20 раз в секунду (50 мс задержка)
    step++;

    // 10 кадров = 0.5 секунды, за это время радиус увеличивается на 1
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

    // Очищаем старые точки
    for (const auto& point : explosionPoints) {
        wf.GotoXY(point.first, point.second);
        putc(' ', stdout);
    }

    explosionPoints.clear();

    // Рассчитываем новые точки взрыва
    calculatePoints();

    // Рисуем взрыв (простая форма - крест)
    for (int r = 1; r <= radius; r++) {
        // Горизонтальная линия
        for (int x = centerX - r; x <= centerX + r; x++) {
            if (x >= 0 && x < 80 && centerY >= 0 && centerY < 25) {
                wf.GotoXY(x, centerY);
                wf.setColor(rand() % 15 + 1);  // Случайный цвет
                putc('*', stdout);
                explosionPoints.push_back({ x, centerY });
            }
        }

        // Вертикальная линия
        for (int y = centerY - r; y <= centerY + r; y++) {
            if (centerX >= 0 && centerX < 80 && y >= 0 && y < 25) {
                wf.GotoXY(centerX, y);
                wf.setColor(rand() % 15 + 1);  // Случайный цвет
                putc('*', stdout);
                explosionPoints.push_back({ centerX, y });
            }
        }
    }
}

void Explosion::calculatePoints() {
    // Дополнительные точки для более сложной формы взрыва
    // Можно добавить диагонали или другие фигуры
    for (int angle = 0; angle < 360; angle += 45) {
        double rad = angle * 3.14159 / 180.0;
        int x = centerX + static_cast<int>(radius * cos(rad));
        int y = centerY + static_cast<int>(radius * sin(rad));

        if (x >= 0 && x < 80 && y >= 0 && y < 25) {
            explosionPoints.push_back({ x, y });
        }
    }
}