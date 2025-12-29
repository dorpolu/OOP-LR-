#pragma once

class myLine
{
private:
    int length;
    double velocity;
    int positionX;
    int positionY;
    int csHeight;
    bool epilepsy;
    int step;  // Текущий шаг линии

public:
    bool moveLine();  // Старый метод (для обратной совместимости)
    bool update();    // Новый метод для пошагового обновления
    bool isFinished(); // Проверка завершения линии
    myLine(int positionX, int positionY, int length, double velocity, bool epilepsy, int csHeight);
};