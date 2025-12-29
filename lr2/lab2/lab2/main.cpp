#include <iostream>
#include <stdlib.h>
#include <Windows.h>
#include <time.h>
#include "app_manager.h"
using namespace std;

// Функция для вывода справки 
void showHelp() {
    std::cout << "Программа 'Матрица'\n"
        << "Использование:\n"
        << "  matrix.exe [скорость] [длина] [режим_эпилепсии]\n"
        << "Параметры:\n"
        << "  frequency         1–30 линий/секунду\n"
        << "  скорость          1–30 символов/сек\n"
        << "  длина             1–30 символов\n"
        << "  режим_эпилепсии   Y/N\n"
        << "\nПример: matrix.exe 5 15 10 Y\n"
        << "Если параметры не указаны — программа запустится в диалоговом режиме.\n"
        << "  probability          1–1000 вероятность взрыва\n"
        << "  rMin                 1–10 минимальный радиус\n"
        << "  rMax                 rMin–10 максимальный радиус\n\n";
}

int main(int argc, char** argv) {
    // Установка кодировки для русских букв
    SetConsoleCP(1251);
    SetConsoleOutputCP(1251);

    srand((unsigned int)time(NULL));  // Исправлено преобразование

    if (argc == 1) {
        // Интерактивный режим (4 параметра)
        app_manager manager;
    }
    else if (argc == 5) {
        // Командная строка: частота скорость длина эпилепсия
        app_manager manager(argv[1], argv[2], argv[3], argv[4]);
    }
    else if (argc == 2) {
        // Помощь
        string arg = argv[1];
        if (arg == "--help" || arg == "/?" || arg == "-h") {
            cout << "Матрица - Лабораторная работа №2\n";
            cout << "Использование:\n";
            cout << "  matrix.exe [частота] [скорость] [длина] [эпилепсия]\n";
            cout << "  matrix.exe --help (справка)\n";
            cout << "  matrix.exe (интерактивный режим)\n\n";
            cout << "Параметры:\n";
            cout << "  частота: 1-30 линий в секунду\n";
            cout << "  скорость: 1-30 символов в секунду\n";
            cout << "  длина: 1-30 символов\n";
            cout << "  эпилепсия: Y/N (вкл/выкл)\n";
        }
        else {
            cout << "Неверный аргумент. Используйте --help для справки.\n";
        }
    }
    else {
        cout << "Неверное количество аргументов. Используйте:\n";
        cout << "  matrix.exe [частота] [скорость] [длина] [эпилепсия]\n";
        cout << "  matrix.exe --help (справка)\n";
        cout << "  matrix.exe (интерактивный режим)\n";
    }
    return 0;
}