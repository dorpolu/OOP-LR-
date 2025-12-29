#pragma once
#include "LinkedList.h"
#include "ArrayList.h"
#include <chrono>

class Figure;

class app_manager
{
private:
    int consoleWidth;
    int consoleHeight;

    int frequency;
    int length;
    int velocity;
    bool epilepsy;

    int explosionProbability;
    int minExplosionRadius;
    int maxExplosionRadius;

    LinkedList<Figure*> figures;
    ArrayList<std::chrono::steady_clock::time_point> animationTimes;

    void getArguments();
    int generateX();
    void startMove();
    void cleanup();

public:
    app_manager();
    app_manager(char* freq, char* vel, char* len, char* epi,
        char* expProb, char* minRad, char* maxRad);
    ~app_manager();
};