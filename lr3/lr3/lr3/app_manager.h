#pragma once
#include <vector>

// Предварительное объявление
class Figure;

class app_manager
{
private:
    int consoleWidth;
    int consoleHeight;

    // Параметры из 2-й лабораторной
    int frequency;      // Частота линий
    int length;         // Длина линии
    int velocity;       // Скорость линии
    bool epilepsy;      // Режим эпилепсии

    // Новые параметры для 3-й лабораторной
    int explosionProbability;   // Вероятность взрыва 1-1000
    int minExplosionRadius;     // Минимальный радиус 1-10
    int maxExplosionRadius;     // Максимальный радиус 1-10

    // Коллекция фигур
    std::vector<Figure*> figures;

    // Методы (только объявления)
    void getArguments();
    int generateX();
    void startMove();
    void cleanup();

public:
    // Конструкторы
    app_manager();  // По умолчанию
    ~app_manager(); // Деструктор

    // Конструктор с параметрами командной строки
    app_manager(char* freq, char* vel, char* len, char* epi,
        char* expProb, char* minRad, char* maxRad);
};