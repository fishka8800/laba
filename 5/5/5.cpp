#include "H.h"
#include <iostream>
#include <sstream>
#include <vector>
#include <windows.h>

using namespace std;

int main() {
    SetConsoleCP(1251);
    SetConsoleOutputCP(1251);

    int choice;
    cout << "Выберите задачу: ";
    cin >> choice;

    switch (choice) {
        case 1: {
            string49();
        }
             break;
        case 2: {
            str21();
        }
             break;
        case 3: {
            str22();
        }
              break;
        case 4: {
            str39();
        }
              break;
        case 5: {
            str34();
        }
              break;
        case 6: {
            task6_3();
        }
              break;
        case 7: {
            five9();
        }
              break;
        default:
            cout << "Ошибка! ВВеден неверный номер задачи. Попробуйте сделать ввод ещё раз" << endl;
            break;
    }
    return 0;
}