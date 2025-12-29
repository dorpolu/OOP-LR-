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
#include <algorithm>

using namespace std;

// Деструктор
app_manager::~app_manager() {
    for (auto figure : figures) {
        delete figure;
    }
    figures.clear();
}

// Генерация случайной X координаты
int app_manager::generateX() {
    return rand() % consoleWidth;
}

// Ввод параметров
void app_manager::getArguments() {
    // Ввод частоты (1-30)
    cout << "Частота генерации линий 1-30 (линий в секунду): ";
    cin >> frequency;
    while (frequency < 1 || frequency > 30) {
        cout << "Ошибка! Введите от 1 до 30: ";
        cin >> frequency;
    }

    // Ввод скорости (1-30)
    cout << "Скорость линии 1-30 (символов в секунду): ";
    cin >> velocity;
    while (velocity < 1 || velocity > 30) {
        cout << "Ошибка! Введите от 1 до 30: ";
        cin >> velocity;
    }

    // Ввод длины (1-30)
    cout << "Длина линии 1-30 (символов): ";
    cin >> length;
    while (length < 1 || length > 30) {
        cout << "Ошибка! Введите от 1 до 30: ";
        cin >> length;
    }

    // Ввод эпилепсии
    char epi;
    cout << "Режим эпилепсии Y/N (вкл/выкл): ";
    cin >> epi;
    while (epi != 'Y' && epi != 'y' && epi != 'N' && epi != 'n') {
        cout << "Ошибка! Введите Y или N: ";
        cin >> epi;
    }
    epilepsy = (epi == 'Y' || epi == 'y');

    // НОВЫЕ параметры для 3-й лабораторной

    // Вероятность взрыва (1-1000)
    cout << "Вероятность взрыва 1-1000: ";
    cin >> explosionProbability;
    while (explosionProbability < 1 || explosionProbability > 1000) {
        cout << "Ошибка! Введите от 1 до 1000: ";
        cin >> explosionProbability;
    }

    // Минимальный радиус (1-10)
    cout << "Минимальный радиус взрыва 1-10: ";
    cin >> minExplosionRadius;
    while (minExplosionRadius < 1 || minExplosionRadius > 10) {
        cout << "Ошибка! Введите от 1 до 10: ";
        cin >> minExplosionRadius;
    }

    // Максимальный радиус (1-10, не меньше минимального)
    cout << "Максимальный радиус взрыва 1-10 (не меньше " << minExplosionRadius << "): ";
    cin >> maxExplosionRadius;
    while (maxExplosionRadius < 1 || maxExplosionRadius > 10 || maxExplosionRadius < minExplosionRadius) {
        cout << "Ошибка! Введите от 1 до 10, не меньше " << minExplosionRadius << ": ";
        cin >> maxExplosionRadius;
    }
}

// Главный цикл движения
void app_manager::startMove() {
    bool running = true;
    int linesGeneratedThisSecond = 0;
    auto startTime = chrono::steady_clock::now();

    // Временный вектор для новых взрывов (чтобы избежать изменения figures во время итерации)
    vector<Figure*> newExplosions;

    while (running) {
        auto currentTime = chrono::steady_clock::now();
        auto elapsed = chrono::duration_cast<chrono::milliseconds>(currentTime - startTime).count();

        // Генерация линий по частоте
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
                figures.push_back(newLine);
                linesGeneratedThisSecond++;
            }
        }

        // Сброс счетчика каждую секунду
        if (elapsed >= 1000) {
            startTime = currentTime;
            linesGeneratedThisSecond = 0;
        }

        // Очищаем вектор новых взрывов
        newExplosions.clear();

        // Обновление всех фигур и сбор взрывов
        for (auto figure : figures) {
            figure->update();

            // Проверяем, является ли фигура линией и нужно ли создать взрыв
            Line* line = dynamic_cast<Line*>(figure);
            if (line && line->checkExplosion() && !line->isFinished()) {
                // Создаем взрыв
                Explosion* explosion = new Explosion(
                    line->getX(),
                    line->getY(),
                    line->getExplosionRadius()
                );
                newExplosions.push_back(explosion);

                // Уменьшаем длину линии
                line->decreaseLength();
            }
        }

        // Добавляем новые взрывы в основной вектор
        for (auto explosion : newExplosions) {
            figures.push_back(explosion);
        }

        // Отрисовка всех фигур
        for (auto figure : figures) {
            figure->draw();
        }

        // Очистка завершенных фигур
        cleanup();

        // Задержка
        this_thread::sleep_for(chrono::milliseconds(50));
    }
}

// Очистка завершенных фигур
void app_manager::cleanup() {
    for (size_t i = 0; i < figures.size();) {
        if (figures[i]->isFinished()) {
            delete figures[i];
            figures.erase(figures.begin() + i);
        }
        else {
            i++;
        }
    }
}

// Конструктор по умолчанию
app_manager::app_manager()
    : frequency(0), length(0), velocity(0), epilepsy(false),
    explosionProbability(0), minExplosionRadius(0), maxExplosionRadius(0),
    consoleWidth(0), consoleHeight(0) {

    setlocale(0, "");

    // Инициализация генератора случайных чисел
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

// Конструктор с параметрами командной строки
app_manager::app_manager(char* freq, char* vel, char* len, char* epi,
    char* expProb, char* minRad, char* maxRad)
    : consoleWidth(0), consoleHeight(0) {

    setlocale(0, "");

    // Инициализация генератора случайных чисел
    srand(static_cast<unsigned int>(time(nullptr)));

    // Преобразование параметров
    frequency = atoi(freq);
    velocity = atoi(vel);
    length = atoi(len);

    char _epi = epi[0];
    epilepsy = (_epi == 'Y' || _epi == 'y');

    explosionProbability = atoi(expProb);
    minExplosionRadius = atoi(minRad);
    maxExplosionRadius = atoi(maxRad);

    // Валидация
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
        getArguments();  // Переходим в интерактивный режим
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