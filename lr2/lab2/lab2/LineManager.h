#pragma once
#include <vector>
#include <chrono>
#include "myLine.h"

class LineManager {
private:
    std::vector<myLine*> activeLines;
    int frequency;
    int consoleHeight;

    // Для управления временем
    std::chrono::steady_clock::time_point lastSecond;
    int linesGeneratedThisSecond;
    std::vector<int> delays;
    int currentDelayIndex;

public:
    LineManager(int freq, int height);
    ~LineManager();

    void update(int consoleWidth, int length, double velocity, bool epilepsy);
    void generateDelays();
};