#include "app_manager.h"
#include "myLine.h"
#include "winFunc.h"

#ifndef define
#include <iostream>
#include <stdlib.h>
#include <Windows.h>
#include <time.h>
#include <vector>
#include <algorithm>
#include <chrono>
#include <string>      // ДОБАВЛЕНО для работы с string
using namespace std;
#endif // !define

int app_manager::generateX() {
    int x = rand() % consoleWidth;  
    return x;
}

void app_manager::getArguments() {
    bool flagFreq = false;
    bool flagVel = false;
    bool flagLength = false;
    bool flagEpilepsy = false;

    // ВВОД: ЧАСТОТА
    while (!flagFreq) {
        cout << "Частота генерации линий 1-30 (линий в секунду): ";
        int freq;
        try {
            cin >> freq;
            if (cin.fail()) {
                throw invalid_argument("Ошибка: некорректный ввод. Ожидалось целое число.");
            }
            if (freq > 0 && freq <= 30) {
                this->frequency = freq;
                flagFreq = true;
            }
            else {
                cout << "Ошибка: частота должна быть в диапазоне от 1 до 30.\n";
            }
        }
        catch (const invalid_argument& e) {
            cout << e.what() << endl;
            cin.clear();
            cin.ignore(1000, '\n');  // Улучшена очистка буфера
        }
    }

    // ВВОД: СКОРОСТЬ
    while (!flagVel) {
        cout << "Скорость линии 1-30 (символов в секунду): ";
        int vel;
        try {
            cin >> vel;
            if (cin.fail()) {
                throw invalid_argument("Ошибка: некорректный ввод. Ожидалось целое число.");
            }
            if (vel > 0 && vel <= 30) {
                this->velocity = vel;
                flagVel = true;
            }
            else {
                cout << "Ошибка: скорость должна быть в диапазоне от 1 до 30.\n";
            }
        }
        catch (const invalid_argument& e) {
            cout << e.what() << endl;
            cin.clear();
            cin.ignore(1000, '\n');
        }
    }

    // ВВОД: ДЛИНА
    while (!flagLength) {
        cout << "Длина линии 1-30 (символов): ";
        int len;
        try
        {
            cin >> len;
            if (cin.fail()) {
                throw invalid_argument("Ошибка: некорректный ввод. Ожидалось целое число.");
            }
            if (len > 0 && len <= 30) {
                this->length = len;
                flagLength = true;
            }
            else {
                cout << "Ошибка: длина должна быть в диапазоне от 1 до 30.\n";
            }
        }
        catch (const invalid_argument& e)
        {
            cout << e.what() << endl;
            cin.clear();
            cin.ignore(1000, '\n');
        }
    }

    // ВВОД: РЕЖИМ ЭПИЛЕПСИИ С ПРОВЕРКОЙ НА ОДНУ БУКВУ
    while (!flagEpilepsy) {
        cout << "Режим эпилепсии Y/N (вкл/выкл): ";
        string input;  // ИЗМЕНЕНО: используем string вместо char
        try
        {
            cin >> input;

            // Проверка: ввод не должен быть пустым
            if (cin.fail() || input.empty()) {
                throw invalid_argument("Ошибка: некорректный ввод.");
            }

            // Проверка: должна быть введена РОВНО ОДНА буква
            if (input.length() != 1) {
                cout << "Ошибка: необходимо ввести РОВНО ОДНУ букву Y или N\n";
                cin.clear();
                cin.ignore(1000, '\n');
                continue;  // Возвращаемся к началу цикла
            }

            char epi = input[0];  // Берем первый (и единственный) символ

            // Проверка: должна быть именно Y или N (в любом регистре)
            if (epi == 'Y' || epi == 'y' || epi == 'N' || epi == 'n') {
                epi == 'Y' || epi == 'y' ? this->epilepsy = true : this->epilepsy = false;
                flagEpilepsy = true;
            }
            else {
                cout << "Ошибка: необходимо ввести букву Y (да) или N (нет)\n";
            }
        }
        catch (const invalid_argument& e)
        {
            cout << e.what() << endl;
            cin.clear();
            cin.ignore(1000, '\n');
        }
    }
}

void app_manager::startMove() {
    bool flag = true;
    linesGeneratedThisSecond = 0;
    startTime = chrono::steady_clock::now();

    // Коллекция активных линий
    vector<myLine*> activeLines;

    // Генерируем случайные задержки для первой секунды
    vector<int> delays;
    for (int i = 0; i < frequency; i++) {
        delays.push_back(rand() % 1000);  // случайные задержки 0-999 мс
    }
    sort(delays.begin(), delays.end());  // сортируем по возрастанию

    int delayIndex = 0;

    while (flag) {
        auto currentTime = chrono::steady_clock::now();
        auto elapsed = chrono::duration_cast<chrono::milliseconds>(currentTime - startTime).count();

        // Если прошла секунда - генерируем новые задержки
        if (elapsed >= 1000) {
            startTime = currentTime;
            linesGeneratedThisSecond = 0;
            delays.clear();
            for (int i = 0; i < frequency; i++) {
                delays.push_back(rand() % 1000);
            }
            sort(delays.begin(), delays.end());
            delayIndex = 0;
        }

        // Создаем линии в нужные моменты времени
        if (linesGeneratedThisSecond < frequency && delayIndex < (int)delays.size()) {
            if (elapsed >= delays[delayIndex]) {
                myLine* newLine = new myLine(generateX(), this->consoleHeight - 1,
                    this->length, (double)this->velocity,
                    this->epilepsy, this->consoleHeight);
                activeLines.push_back(newLine);
                linesGeneratedThisSecond++;
                delayIndex++;
            }
        }

        // Обновляем все активные линии
        for (size_t i = 0; i < activeLines.size(); ) {
            if (activeLines[i]->isFinished()) {
                delete activeLines[i];
                activeLines.erase(activeLines.begin() + i);
            }
            else {
                activeLines[i]->update();
                i++;
            }
        }

        // Небольшая пауза для снижения нагрузки на CPU
        Sleep(10);
    }

    // Очистка памяти
    for (auto line : activeLines) {
        delete line;
    }
}

app_manager::app_manager() {
    setlocale(0, "");
    winFunc functional;
    getArguments();
    functional.cleanConsole();
    functional.changeCursor();
    functional.setConsoleSize();
    this->consoleHeight = functional.getCsHeight();
    this->consoleWidth = functional.getCsWidth();
    startMove();
}

app_manager::app_manager(char* freq, char* vel, char* len, char* epi) {
    setlocale(0, "");

    // ПРЕОБРАЗОВАНИЕ ПАРАМЕТРОВ
    string epilepsyStr = epi;  // Преобразуем char* в string для проверки
    int _frequency = atoi(freq);
    int _velocity = atoi(vel);
    int _length = atoi(len);
    char _epilepsy = (epilepsyStr.empty() ? '\0' : epilepsyStr[0]);

    bool hasError = false;  // Флаг для отслеживания ошибок

    // ДЕТАЛЬНАЯ ПРОВЕРКА ВСЕХ ПАРАМЕТРОВ
    // Проверка частоты
    if (_frequency < 1 || _frequency > 30) {
        cout << "Ошибка: частота должна быть от 1 до 30.\n";
        hasError = true;
    }

    // Проверка скорости
    if (_velocity < 1 || _velocity > 30) {
        cout << "Ошибка: скорость должна быть от 1 до 30.\n";
        hasError = true;
    }

    // Проверка длины
    if (_length < 1 || _length > 30) {
        cout << "Ошибка: длина должна быть от 1 до 30.\n";
        hasError = true;
    }

    // Проверка режима эпилепсии
    if (epilepsyStr.length() != 1) {
        cout << "Ошибка: режим эпилепсии должен быть одной буквой (Y или N).\n";
        hasError = true;
    }
    else if (_epilepsy != 'Y' && _epilepsy != 'y' &&
        _epilepsy != 'N' && _epilepsy != 'n') {
        cout << "Ошибка: режим эпилепсии должен быть Y (да) или N (нет).\n";
        hasError = true;
    }

    // Если есть ошибки - переходим в интерактивный режим
    if (hasError) {
        cout << " Обнаружены ошибки в параметрах командной строки.    \n";
        cout << " Программа переходит в интерактивный режим ввода... \n";

        // Очищаем консоль перед переходом в интерактивный режим
        winFunc functional;
        functional.cleanConsole();
        functional.changeCursor();

        getArguments();  // Переходим в интерактивный режим

        // Получаем размеры консоли после ввода параметров
        functional.setConsoleSize();
        this->consoleHeight = functional.getCsHeight();
        this->consoleWidth = functional.getCsWidth();

        startMove();
        return;  // Выходим из конструктора
    }
    else {
        // Все параметры корректны
        this->frequency = _frequency;
        this->velocity = _velocity;
        this->length = _length;
        this->epilepsy = (_epilepsy == 'Y' || _epilepsy == 'y');
    }

    winFunc functional;
    functional.setConsoleSize();
    this->consoleHeight = functional.getCsHeight();
    this->consoleWidth = functional.getCsWidth();

    functional.cleanConsole();
    functional.changeCursor();
    startMove();
}