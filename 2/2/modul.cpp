#include "H.h"
#include <iomanip>
#include <sstream>

using namespace std;

// --- Задача 1 ---
void solveExamTaskC1() {
    int N;
    cin >> N;

    int minDuration = numeric_limits<int>::max();
    int bestYear = 0;
    int bestMonth = 0;

    for (int i = 0; i < N; i++) {
        int code, year, month, duration;

        cout << "введите код клиента: ";
        cin >> code;
        cout << "введите год: ";
        cin >> year;
        cout << "введите месяц: ";
        cin >> month;
        cout << "введите проолжительность занятий(в часах): ";
        cin >> duration;

        // Проверка диапазонов 
        bool isValid = true;

        if (code < 10 || code > 99) isValid = false;
        if (year < 2000 || year > 2010) isValid = false;
        if (month < 1 || month > 12) isValid = false;
        if (duration < 1 || duration > 30) isValid = false;

        // Обрабатываем только корректные данные
        if (isValid) {
            if (duration <= minDuration) {
                minDuration = duration;
                bestYear = year;
                bestMonth = month;
            }
        }
    }

    cout << minDuration << " " << bestYear << " " << bestMonth << endl;
}

// --- Задача 2 ---
void inputFigure(Figure& fig) {
    cout << "Введите цвет фигуры: ";
    cin >> fig.color;

    int typeChoice;
    cout << "Выберите тип фигуры (1 - круг, 2 - квадрат, 3 - отрезок): ";
    cin >> typeChoice;

    switch (typeChoice) {
    case 1:
        fig.type = FigureType::CIRCLE;
        cout << "Введите радиус (short int): ";
        cin >> fig.data.radius;
        break;
    case 2:
        fig.type = FigureType::SQUARE;
        cout << "Введите длину стороны (int): ";
        cin >> fig.data.side;
        break;
    case 3:
        fig.type = FigureType::SEGMENT;
        cout << "Введите длину отрезка (float): ";
        cin >> fig.data.length;
        break;
    default:
        cout << "Неверный выбор. Создается круг по умолчанию.\n";
        fig.type = FigureType::CIRCLE;
        fig.data.radius = 0;
    }
}

void solveFigureTask() {
    int N;
    cout << "Введите количество фигур: ";
    cin >> N;

    vector<Figure> figures(N);
    for (int i = 0; i < N; ++i) {
        cout << "\nФигура " << (i + 1) << ":\n";
        inputFigure(figures[i]);
    }

    // Сохранение в файл
    ofstream outFile("figures.txt");
    if (!outFile) {
        cerr << "Не удалось открыть файл для записи.\n";
        return;
    }

    for (const auto& fig : figures) {
        outFile << fig.color << " ";
        switch (fig.type) {
        case FigureType::CIRCLE:
            outFile << "CIRCLE " << fig.data.radius << "\n";
            break;
        case FigureType::SQUARE:
            outFile << "SQUARE " << fig.data.side << "\n";
            break;
        case FigureType::SEGMENT:
            outFile << "SEGMENT " << fig.data.length << "\n";
            break;
        }
    }
    outFile.close();

    // Вывод таблицы
    cout << "\n--- Содержимое файла figures.txt ---\n";
    cout << left << setw(10) << "Цвет"
        << setw(10) << "Тип"
        << "Параметр\n";
    cout << string(35, '-') << "\n";

    ifstream inFile("figures.txt");
    string line;
    while (getline(inFile, line)) {
        istringstream iss(line);
        string color, typeStr;
        iss >> color >> typeStr;

        if (typeStr == "CIRCLE") {
            short r; iss >> r;
            cout << left << setw(10) << color
                << setw(10) << "Круг" << r << "\n";
        }
        else if (typeStr == "SQUARE") {
            int s; iss >> s;
            cout << left << setw(10) << color
                << setw(10) << "Квадрат" << s << "\n";
        }
        else if (typeStr == "SEGMENT") {
            float l; iss >> l;
            cout << left << setw(10) << color
                << setw(10) << "Отрезок" << l << "\n";
        }
    }
    inFile.close();
}

// --- Задача 3 ---
// Функция добавления автомобиля
void addCar(vector<Car>& cars) {
    string brand, model;
    int year;

    cout << "\n=== ДОБАВЛЕНИЕ АВТОМОБИЛЯ ===\n";
    cout << "Введите марку автомобиля: ";
    getline(cin, brand);

    cout << "Введите модель автомобиля: ";
    getline(cin, model);

    cout << "Введите год выпуска: ";
    cin >> year;
    cin.ignore(); // Очистка буфера

    // Проверка корректности года
    if (year < 1886) { // Первый автомобиль был создан в 1886
        cout << "Предупреждение: указан слишком старый год!\n";
    }
    else if (year > 2025) {
        cout << "Предупреждение: указан год из будущего!\n";
    }

    // Добавление автомобиля в список
    cars.push_back(Car(brand, model, year));
    cout << "Автомобиль успешно добавлен!\n";
}

// Функция вывода информации об одном автомобиле
void displayCarInfo(const Car& car) {
    cout << "Марка: " << car.brand
        << ", Модель: " << car.model
        << ", Год выпуска: " << car.year << endl;
}

// Функция вывода всех автомобилей
void displayAllCars(const vector<Car>& cars) {
    if (cars.empty()) {
        cout << "Список автомобилей пуст!\n";
        return;
    }

    cout << "\n=== СПИСОК ВСЕХ АВТОМОБИЛЕЙ ===\n";
    cout << "Всего автомобилей: " << cars.size() << endl;
    cout << "--------------------------------\n";

    for (size_t i = 0; i < cars.size(); i++) {
        cout << i + 1 << ". ";
        displayCarInfo(cars[i]);
    }
}

// Функция подсчета автомобилей определенной марки
int countCarsByBrand(const vector<Car>& cars, const string& brand) {
    int count = 0;
    for (const auto& car : cars) {
        if (car.brand == brand) ++count;
    }
    return count;
}

// Функция поиска автомобилей по диапазону годов
vector<Car> findCarsByYearRange(const vector<Car>& cars, int startYear, int endYear) {
    vector<Car> result;

    // Проверка корректности диапазона
    if (startYear > endYear) {
        swap(startYear, endYear);
        cout << "Диапазон скорректирован: " << startYear << " - " << endYear << endl;
    }

    for (const auto& car : cars) {
        if (car.year >= startYear && car.year <= endYear) {
            result.push_back(car);
        }
    }

    return result;
}

// Функция подсчета среднего года выпуска
double calculateAverageYear(const vector<Car>& cars) {
    if (cars.empty()) {
        return 0.0;
    }

    double sum = 0;
    for (const auto& car : cars) {
        sum += car.year;
    }

    return sum / cars.size();
}

void solveCarTask() {
    vector<Car> cars; // Список автомобилей
    int choice;

    do {
        cout << "\n=== МЕНЮ УПРАВЛЕНИЯ АВТОМОБИЛЯМИ ===\n";
        cout << "1. Добавить автомобиль\n";
        cout << "2. Показать все автомобили\n";
        cout << "3. Подсчитать автомобили по марке\n";
        cout << "4. Найти автомобили по диапазону годов\n";
        cout << "5. Вычислить средний год выпуска\n";
        cout << "6. Выйти\n";
        cout << "Выберите действие: ";
        cin >> choice;

        // Очистка буфера ввода
        cin.ignore(numeric_limits<streamsize>::max(), '\n');

        switch (choice) {
        case 1:
            addCar(cars);
            break;

        case 2:
            displayAllCars(cars);
            break;

        case 3: {
            string brand;
            cout << "Введите марку для подсчета: ";
            getline(cin, brand);
            int count = countCarsByBrand(cars, brand);
            cout << "Автомобилей марки \"" << brand << "\": " << count << endl;
            break;
        }

        case 4: {
            int startYear, endYear;
            cout << "Введите начальный год: ";
            cin >> startYear;
            cout << "Введите конечный год: ";
            cin >> endYear;
            cin.ignore(); // Очистка буфера

            vector<Car> foundCars = findCarsByYearRange(cars, startYear, endYear);
            cout << "\nНайдено автомобилей: " << foundCars.size() << endl;
            if (!foundCars.empty()) {
                cout << "Список автомобилей в указанном диапазоне:\n";
                for (const auto& car : foundCars) {
                    displayCarInfo(car);
                }
            }
            break;
        }

        case 5:
            if (!cars.empty()) {
                double avgYear = calculateAverageYear(cars);
                cout << "Средний год выпуска всех автомобилей: "
                    << fixed << setprecision(1) << avgYear << endl;
            }
            else {
                cout << "Список автомобилей пуст!\n";
            }
            break;

        case 6:
            cout << "Выход из программы...\n";
            break;

        default:
            cout << "Неверный выбор. Попробуйте снова.\n";
        }

    } while (choice != 6);

}