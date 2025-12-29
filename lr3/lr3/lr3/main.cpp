#include <iostream>
#include <cstdlib>
#include <Windows.h>
#include <ctime>
#include "app_manager.h"

using namespace std;

int main(int argc, char** argv) {
    // Установка кодировки для русских букв
    SetConsoleCP(1251);
    SetConsoleOutputCP(1251);

    if (argc == 1) {
        // Интерактивный режим
        app_manager manager;
    }
    else if (argc == 8) {
        // Командная строка: частота скорость длина эпилепсия вероятность мин_радиус макс_радиус
        app_manager manager(argv[1], argv[2], argv[3], argv[4],
            argv[5], argv[6], argv[7]);
    }
    else if (argc == 2) {
        // Помощь
        string arg = argv[1];
        if (arg == "--help" || arg == "/?" || arg == "-h") {
            cout << "Матрица - Лабораторная работа №3\n";
            cout << "Добавлен эффект взрыва линий\n\n";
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