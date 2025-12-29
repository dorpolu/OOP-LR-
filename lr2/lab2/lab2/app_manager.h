#pragma once
#include <vector>  // ДОБАВЛЕНО
#include <algorithm>  // ДОБАВЛЕНО
#include <chrono>  // ДОБАВЛЕНО

class app_manager
{
private:
    int consoleWidth;
    int consoleHeight;
    int frequency;  // Частота генерации линий
    int length;
    int velocity;
    bool epilepsy;

    // Для управления временем
    int linesGeneratedThisSecond;
    std::chrono::steady_clock::time_point startTime;  // ДОБАВЛЕНО

public:
    void getArguments();
    int generateX();
    void startMove();

    // Обновленные конструкторы
    app_manager(char* frequency, char* velocity, char* length, char* epilepsy);
    app_manager();
};