#ifndef H_H
#define H_H

#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include <limits>

using namespace std;

// Задача 1: Структура для клиента
struct ClientRecord {
    int clientCode;
    int year;
    int month;
    int duration;
};

// Задача 2: Union и структура для геометрической фигуры
enum class FigureType {
    CIRCLE,
    SQUARE,
    SEGMENT
};

union FigureData {
    short radius;     // для круга
    int side;         // для квадрата
    float length;     // для отрезка
};

struct Figure {
    string color;
    FigureType type;
    FigureData data;
};

// Задача 3: Структура автомобиля
struct Car {
    string brand;
    string model;
    int year;

    // Конструктор для удобного создания объектов
    Car(string b, string m, int y) : brand(b), model(m), year(y) {}
};

// ====== Функции задач ======
void solveExamTaskC1();
void inputFigure(Figure& fig);
void solveFigureTask();
void addCar(vector<Car>& cars);
void displayAllCars(const vector<Car>& cars);
void displayCarInfo(const Car& car);
int countCarsByBrand(const vector<Car>& cars, const string& brand);
vector<Car> findCarsByYearRange(const vector<Car>& cars, int startYear, int endYear);
double calculateAverageYear(const vector<Car>& cars);
void solveCarTask();

#endif // H_H