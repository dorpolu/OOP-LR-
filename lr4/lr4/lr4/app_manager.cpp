#include "app_manager.h"
#include "Line.h"
#include "Explosion.h"
#include "winFunc.h"
#include <iostream>
#include <cstdlib>
#include <Windows.h>
#include <ctime>
#include <chrono>
#include <thread>

using namespace std;

app_manager::~app_manager() {
    for (int i = 0; i < figures.size(); i++) {
        delete figures.get(i);
    }
    figures.clear();
}

int app_manager::generateX() {
    return rand() % consoleWidth;
}

void app_manager::getArguments() {
    cout << "Частота генерации линий 1-30 (линий в секунду): ";
    cin >> frequency;
    while (frequency < 1 || frequency > 30) {
        cout << "Ошибка! Введите от 1 до 30: ";
        cin >> frequency;
    }

    cout << "Скорость линии 1-30 (символов в секунду): ";
    cin >> velocity;
    while (velocity < 1 || velocity > 30) {
        cout << "Ошибка! Введите от 1 до 30: ";
        cin >> velocity;
    }

    cout << "Длина линии 1-30 (символов): ";
    cin >> length;
    while (length < 1 || length > 30) {
        cout << "Ошибка! Введите от 1 до 30: ";
        cin >> length;
    }

    char epi;
    cout << "Режим эпилепсии Y/N (вкл/выкл): ";
    cin >> epi;
    while (epi != 'Y' && epi != 'y' && epi != 'N' && epi != 'n') {
        cout << "Ошибка! Введите Y или N: ";
        cin >> epi;
    }
    epilepsy = (epi == 'Y' || epi == 'y');

    cout << "Вероятность взрыва 1-1000: ";
    cin >> explosionProbability;
    while (explosionProbability < 1 || explosionProbability > 1000) {
        cout << "Ошибка! Введите от 1 до 1000: ";
        cin >> explosionProbability;
    }

    cout << "Минимальный радиус взрыва 1-10: ";
    cin >> minExplosionRadius;
    while (minExplosionRadius < 1 || minExplosionRadius > 10) {
        cout << "Ошибка! Введите от 1 до 10: ";
        cin >> minExplosionRadius;
    }

    cout << "Максимальный радиус взрыва 1-10 (не меньше " << minExplosionRadius << "): ";
    cin >> maxExplosionRadius;
    while (maxExplosionRadius < 1 || maxExplosionRadius > 10 || maxExplosionRadius < minExplosionRadius) {
        cout << "Ошибка! Введите от 1 до 10, не меньше " << minExplosionRadius << ": ";
        cin >> maxExplosionRadius;
    }
}

void app_manager::startMove() {
    bool running = true;
    int linesGeneratedThisSecond = 0;
    auto startTime = chrono::steady_clock::now();

    while (running) {
        auto currentTime = chrono::steady_clock::now();
        auto elapsed = chrono::duration_cast<chrono::milliseconds>(currentTime - startTime).count();

        if (linesGeneratedThisSecond < frequency && elapsed < 1000) {
            int chance = (frequency * 100) / 30;
            if (rand() % 100 < chance) {
                Line* newLine = new Line(
                    generateX(),
                    consoleHeight - 1,
                    length,
                    velocity,
                    epilepsy,
                    consoleHeight,
                    explosionProbability,
                    minExplosionRadius,
                    maxExplosionRadius
                );
                figures.add(newLine);
                animationTimes.add(currentTime);
                linesGeneratedThisSecond++;
            }
        }

        if (elapsed >= 1000) {
            startTime = currentTime;
            linesGeneratedThisSecond = 0;
        }

        for (int i = 0; i < figures.size(); i++) {
            figures.get(i)->update();
        }

        LinkedList<Figure*> newExplosions;
        for (int i = 0; i < figures.size(); i++) {
            Line* line = dynamic_cast<Line*>(figures.get(i));
            if (line && line->checkExplosion() && !line->isFinished()) {
                Explosion* explosion = new Explosion(
                    line->getX(),
                    line->getY(),
                    line->getExplosionRadius()
                );
                newExplosions.add(explosion);
                line->decreaseLength();
            }
        }

        for (int i = 0; i < newExplosions.size(); i++) {
            figures.add(newExplosions.get(i));
            animationTimes.add(currentTime);
        }

        for (int i = 0; i < figures.size(); i++) {
            figures.get(i)->draw();
        }

        cleanup();

        this_thread::sleep_for(chrono::milliseconds(50));
    }
}

void app_manager::cleanup() {
    for (int i = 0; i < figures.size();) {
        if (figures.get(i)->isFinished()) {
            delete figures.get(i);
            figures.removeAt(i);
            animationTimes.removeAt(i);
        }
        else {
            i++;
        }
    }
}

app_manager::app_manager()
    : frequency(0), length(0), velocity(0), epilepsy(false),
    explosionProbability(0), minExplosionRadius(0), maxExplosionRadius(0),
    consoleWidth(0), consoleHeight(0) {

    setlocale(0, "");
    srand(static_cast<unsigned int>(time(nullptr)));

    winFunc functional;
    getArguments();
    functional.cleanConsole();
    functional.changeCursor();
    functional.setConsoleSize();
    consoleHeight = functional.getCsHeight();
    consoleWidth = functional.getCsWidth();

    startMove();
}

app_manager::app_manager(char* freq, char* vel, char* len, char* epi,
    char* expProb, char* minRad, char* maxRad)
    : consoleWidth(0), consoleHeight(0) {

    setlocale(0, "");
    srand(static_cast<unsigned int>(time(nullptr)));

    frequency = atoi(freq);
    velocity = atoi(vel);
    length = atoi(len);

    char _epi = epi[0];
    epilepsy = (_epi == 'Y' || _epi == 'y');

    explosionProbability = atoi(expProb);
    minExplosionRadius = atoi(minRad);
    maxExplosionRadius = atoi(maxRad);

    if (frequency < 1 || frequency > 30 ||
        velocity < 1 || velocity > 30 ||
        length < 1 || length > 30 ||
        (_epi != 'Y' && _epi != 'y' && _epi != 'N' && _epi != 'n') ||
        explosionProbability < 1 || explosionProbability > 1000 ||
        minExplosionRadius < 1 || minExplosionRadius > 10 ||
        maxExplosionRadius < 1 || maxExplosionRadius > 10 ||
        maxExplosionRadius < minExplosionRadius) {

        cout << "Ошибка в параметрах командной строки!\n";
        winFunc functional;
        functional.setConsoleSize();
        consoleHeight = functional.getCsHeight();
        consoleWidth = functional.getCsWidth();
        getArguments();
    }
    else {
        winFunc functional;
        functional.setConsoleSize();
        consoleHeight = functional.getCsHeight();
        consoleWidth = functional.getCsWidth();
    }

    winFunc functional;
    functional.cleanConsole();
    functional.changeCursor();

    startMove();
}