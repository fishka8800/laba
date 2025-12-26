#include "H.h"
#include <iostream>

using namespace std;

int main() {

    setlocale(LC_ALL, "Rus");

    int choice;
    cout << "Выберете задачу: ";
    cin >> choice;

    switch (choice) {
        case 1:
            cout << "=== Задача 1: Клиенты фитнес-центра ===\n";
            solveExamTaskC1();
            break;
        case 2:
            cout << "\n=== Задача 2: Геометрические фигуры ===\n";
            solveFigureTask();
            break;
        case 3:
            cout << "\n=== Задача 3: Работа с автомобилями ===\n";
            solveCarTask();
            break;
        default:
            cout << "Нет такой задачи! Повторите ввод ";
            break;
    }
    return 0;
}