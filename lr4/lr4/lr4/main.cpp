#include <iostream>
#include <cstdlib>
#include <Windows.h>
#include <ctime>
#include "app_manager.h"

using namespace std;

int main(int argc, char** argv) {
    SetConsoleCP(1251);
    SetConsoleOutputCP(1251);

    if (argc == 1) {
        app_manager manager;
    }
    else if (argc == 8) {
        app_manager manager(argv[1], argv[2], argv[3], argv[4],
            argv[5], argv[6], argv[7]);
    }
    else if (argc == 2) {
        string arg = argv[1];
        if (arg == "--help" || arg == "/?" || arg == "-h") {
            cout << "Матрица - Лабораторная работа №4\n";
            cout << "Добавлены самописные контейнеры\n\n";
            cout << "Использование:\n";
            cout << "  matrix.exe [частота] [скорость] [длина] [эпилепсия] [вероятность] [мин_радиус] [макс_радиус]\n";
            cout << "  matrix.exe --help (справка)\n";
            cout << "  matrix.exe (интерактивный режим)\n\n";
            cout << "Параметры:\n";
            cout << "  частота: 1-30 линий в секунду\n";
            cout << "  скорость: 1-30 символов в секунду\n";
            cout << "  длина: 1-30 символов\n";
            cout << "  эпилепсия: Y/N (вкл/выкл)\n";
            cout << "  вероятность: 1-1000 (чем больше, тем чаще взрывы)\n";
            cout << "  мин_радиус: 1-10 (минимальный радиус взрыва)\n";
            cout << "  макс_радиус: 1-10 (максимальный, не меньше минимального)\n";
        }
        else {
            cout << "Неверный аргумент. Используйте --help для справки.\n";
        }
    }
    else {
        cout << "Неверное количество аргументов. Используйте:\n";
        cout << "  matrix.exe [частота] [скорость] [длина] [эпилепсия] [вероятность] [мин_радиус] [макс_радиус]\n";
        cout << "  matrix.exe --help (справка)\n";
        cout << "  matrix.exe (интерактивный режим)\n";
    }

    return 0;
}