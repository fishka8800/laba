#include "H.h"
#include <iostream>
#include <sstream>
#include <algorithm>
#include <map>
#include <unordered_map>
#include <cctype>
#include <cmath>
#include <cstdlib>

using namespace std;

// --------------------- ВСПОМОГАТЕЛЬНЫЕ ФУНКЦИИ (локальные) ---------------------

// Проверка, является ли символ кириллицей (в однобайтовой кодировке CP1251)
bool isCyrillic(unsigned char c) {
    return (c >= 0xC0 && c <= 0xFF) || c == 0xA8 || c == 0xB8;
}
//проверка букв (латиница + кириллица)
bool isAlphaOrCyrillic(unsigned char c) {
    return isalpha(c) || isCyrillic(c);
}
//преобразовывает строку в десятисное число
long long stringToDecimal(const string& numStr, int base) { 
    long long result = 0;
    long long power = 1;
    for (auto it = numStr.rbegin(); it != numStr.rend(); ++it) {
        char c = *it;
        int digit;
        if (c >= '0' && c <= '9')
            digit = c - '0';
        else if (c >= 'A' && c <= 'F')
            digit = c - 'A' + 10;
        else if (c >= 'a' && c <= 'f')
            digit = c - 'a' + 10;
        else
            throw invalid_argument("Invalid digit");

        if (digit >= base)
            throw invalid_argument("Digit out of base range");

        result += digit * power;
        power *= base;
    }
    return result;
}

//Преобразование десятичного числа в 14-ричную систему
string decimalToBase14(long long n) {
    if (n == 0) return "0";
    string res;
    const string digits = "0123456789ABCD";
    while (n > 0) {
        res = digits[n % 14] + res;
        n /= 14;
    }
    return res;
}

bool isPunctuation(char c) {
    return ispunct(static_cast<unsigned char>(c)) != 0;
}

// Вспомогательная функция: разбить строку на слова по пробелам (сохраняя только непустые)
vector<string> splitIntoWords(const string& s) {
    istringstream iss(s);
    vector<string> words;
    string word;
    while (iss >> word) {
        words.push_back(word);
    }
    return words;
}

// --------------------- РЕАЛИЗАЦИИ ЗАДАЧ ---------------------

string task1_transformWords(const vector<string>& words) {
    string result;
    for (size_t i = 0; i < words.size(); ++i) {
        if (!words[i].empty()) {
            char last = words[i].back();
            string newWord = words[i];
            for (size_t j = 0; j < newWord.size() - 1; ++j) {
                if (newWord[j] == last)
                    newWord[j] = '.';
            }
            result += newWord;
        }
        if (i != words.size() - 1)
            result += ' ';
    }
    return result;
}

string toLowerCase(const string& s) {
    string result;
    result.reserve(s.size());

    for (unsigned char c : s) {
        // Латинские буквы — стандартно
        if (c >= 'A' && c <= 'Z') {
            result += c + ('a' - 'A');
        }
        // Кириллица в CP1251
        else if (c >= 0xC0 && c <= 0xFF) {
            // А-Я (0xC0-0xDF) → а-я (0xE0-0xFF)
            if (c <= 0xDF) {
                result += c + 0x20;
            }
            // Ё (0xA8) → ё (0xB8)
            else if (c == 0xA8) {
                result += 0xB8;
            }
            // остальное (а-я, ё) — уже строчные или не буквы
            else {
                result += c;
            }
        }
        // остальные символы без изменений
        else {
            result += c;
        }
    }
    return result;
}

// Функция проверки типа символа
bool checkCharType(char c, int type) {
    unsigned char uc = static_cast<unsigned char>(c);

    switch (type) {
    case 1: { // буква латиницы или кириллицы
        // Латиница
        if (isalpha(uc)) return true;
        // Кириллица: А-Я, а-я, Ё, ё
        return (uc >= 0xC0 && uc <= 0xDF) ||   // А-Я
            (uc >= 0xE0 && uc <= 0xFF) ||   // а-я
            uc == 0xA8 ||                   // Ё
            uc == 0xB8;                     // ё
    }
    case 2: // цифра от '0' до '9'
        return isdigit(uc);
    case 3: { // строчная буква
        // Латиница
        if (islower(uc)) return true;
        // Кириллица: а-я, ё
        return (uc >= 0xE0 && uc <= 0xFF) || uc == 0xB8;
    }
    case 4: { // прописная (заглавная) буква
        // Латиница
        if (isupper(uc)) return true;
        // Кириллица: А-Я, Ё
        return (uc >= 0xC0 && uc <= 0xDF) || uc == 0xA8;
    }
    case 5: // управляющие символы и пробел (0..32)
        return uc <= 32;
    default:
        return false;
    }
}

string task4_uniqueChars(const string& s) {
    map<char, int> freq;
    for (char c : s) {
        if (!isPunctuation(c)) {
            freq[c]++;
        }
    }
    string res;
    for (char c : s) {
        if (!isPunctuation(c) && freq[c] == 1) {
            res += c;
        }
    }
    return res;
}

string task5_binToBase14(const string& binStr) {
    for (char c : binStr)
        if (c != '0' && c != '1')
            throw invalid_argument("Not a binary string");
    if (binStr.empty()) return "0";
    long long dec = stringToDecimal(binStr, 2);
    return decimalToBase14(dec);
}

string task6_morseEncode(const string& text) {
    static const unordered_map<char, string> morse = {
        {'A', ".-"}, {'B', "-..."}, {'C', "-.-."}, {'D', "-.."}, {'E', "."},
        {'F', "..-."}, {'G', "--."}, {'H', "...."}, {'I', ".."}, {'J', ".---"},
        {'K', "-.-"}, {'L', ".-.."}, {'M', "--"}, {'N', "-."}, {'O', "---"},
        {'P', ".--."}, {'Q', "--.-"}, {'R', ".-."}, {'S', "..."}, {'T', "-"},
        {'U', "..-"}, {'V', "...-"}, {'W', ".--"}, {'X', "-..-"}, {'Y', "-.--"},
        {'Z', "--.."},
        {'0', "-----"}, {'1', ".----"}, {'2', "..---"}, {'3', "...--"}, {'4', "....-"},
        {'5', "....."}, {'6', "-...."}, {'7', "--..."}, {'8', "---.."}, {'9', "----."},
        { 'А', ".-" }, {'Б', "-..."}, {'В', ".--"}, {'Г', "--."}, {'Д', "-.."},
        {'Е', "."}, {'Ж', "...-"}, {'З', "--.."}, {'И', ".."}, {'Й', ".---"},
        {'К', "-.-"}, {'Л', ".-.."}, {'М', "--"}, {'Н', "-."}, {'О', "---"},
        {'П', ".--."}, {'Р', ".-."}, {'С', "..."}, {'Т', "-"}, {'У', "..-"},
        {'Ф', "..-."}, {'Х', "...."}, {'Ц', "-.-."}, {'Ч', "---."}, {'Ш', "----"},
        {'Щ', "--.-"},{'Ъ', "--.--"}, {'Ы', "-.--"}, {'Ь', "-..-"}, {'Э', "..-.."}, 
        {'Ю', "..--"},{'Я', ".-.-"},
    };

    string result;
    bool first = true;
    for (char c : text) {
        char up = toupper(static_cast<unsigned char>(c));
        if (morse.count(up)) {
            if (!first) result += ' ';
            result += morse.at(up);
            first = false;
        }
    }
    return result;
}

void task7_convertFile(const string& FN1, const string& FN2) {
    ifstream in(FN1);
    ofstream out(FN2);
    if (!in.is_open() || !out.is_open()) {
        throw runtime_error("File error");
    }

    string line;
    while (getline(in, line)) {
        size_t eq = line.find('=');
        if (eq == string::npos) {
            out << line << '\n';
            continue;
        }

        string left = line.substr(0, eq);
        size_t openB = left.find('(');
        size_t closeB = left.find(')');
        if (openB == string::npos || closeB == string::npos || closeB <= openB) {
            out << line << '\n';
            continue;
        }

        string numStr = left.substr(0, openB);
        string baseStr = left.substr(openB + 1, closeB - openB - 1);

        // Удалим пробелы
        numStr.erase(remove_if(numStr.begin(), numStr.end(), ::isspace), numStr.end());
        baseStr.erase(remove_if(baseStr.begin(), baseStr.end(), ::isspace), baseStr.end());

        if (numStr.empty() || baseStr.empty()) {
            out << line << '\n';
            continue;
        }

        try {
            int base = stoi(baseStr);
            if (base < 2 || base > 16) throw invalid_argument("");
            long long dec = stringToDecimal(numStr, base);
            out << numStr << " (" << base << ") = " << dec << '\n';
        }
        catch (...) {
            out << line << '\n';
        }
    }
}
void string49() {
    string sentence1 = GenerateString();

    cout << "=== Задача 1 ===\n";
    vector<string> words1 = splitIntoWords(sentence1);
    cout << "Было: " << sentence1 << "\n";
    cout << "Стало: " << task1_transformWords(words1) << "\n\n";
}
void str21() {
    string sentence2 = GenerateString();

    cout << "=== Задача 2 ===\n";
    cout << "Было: " << sentence2 << "\n";
    cout << "Стало: " << toLowerCase(sentence2) << "\n\n";
}
int str22() {
    string sentence3 = GenerateString();

    char c;
    int type;

    cout << "Введите символ: ";
    cin.get(c); // читаем символ, включая пробелы и управляющие

    cout << "Выберите тип (1-5): ";
    cin >> type;

    if (type < 1 || type > 5) {
        cout << "Неверный тип!" << endl;
        return 1;
    }

    bool result = checkCharType(c, type);
    cout << (result ? "True" : "False") << endl;

    return 0;
}
void str39(){
    string sentence4 = GenerateString();

    cout << "=== Задача 4 ===\n";
    cout << "Вход: " << sentence4 << "\n";
    cout << "Уникальные символы: " << task4_uniqueChars(sentence4) << "\n\n";
}
void str34() {
    string sentence5 = GenerateString1();

    cout << "=== Задача 5 ===\n";
    cout << "Двоичное: " << sentence5 << "\n";
    cout << "В 14-ричной: " << task5_binToBase14(sentence5) << "\n\n"; // 123 = 8*14 + 11 → "8B"
}
void task6_3() {
    string sentence6 = GenerateString();

    cout << "=== Задача 6 (Морзе) ===\n";
    cout << "Сообщение: " << sentence6 << "\n";
    cout << "Морзе: " << task6_morseEncode(sentence6) << "\n\n";
}
void five9() {
    string sentence7 = GenerateString();

    cout << "=== Задача 7 ===\n";
    // Подготовим пример входного файла
    ofstream example("FN1.txt");
    if (example.is_open()) {
        example << "1010 (2) =\n";
        example << "1A (16) =\n";
        example << "77 (8) =\n";
        example.close();
        cout << "Создан файл FN1.txt с примерами.\n";
        try {
            task7_convertFile("FN1.txt", "FN2.txt");
            cout << "Результат записан в FN2.txt\n";
        }
        catch (const exception& e) {
            cout << "Ошибка при обработке файла: " << e.what() << "\n";
        }
    }
    else {
        cout << "Не удалось создать input.txt\n";
    }
}
string GenerateString() {
    using namespace std;
    int choice;
    cout << "Выберите способ заполнения строки: " << endl
        << "1) Из файла a.txt" << endl
        << "2) С клавиатуры" << endl
        << "3) Рандомно" << endl;
    cin >> choice;

    string result;
    switch (choice) {
    case 1: {
        ifstream file("a.txt");
        if (!file.is_open()) {
            cout << "Ошибка открытия файла!" << endl;
            return "";
        }

        getline(file, result);

        file.close();
        break;
    }
    case 2: {
        cout << "Введите строчку: " << endl;
        getline(cin.ignore(), result);
        break;
    }
    case 3: {
        const char letters[] = "abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZабвгдеёжзийклмнопрстуфхцчшщъыьэюяАБВГДЕЁЖЗИЙКЛМНОПРСТУФХЦЧШЩЭЮЯ ";
        size_t length;

        cout << "Введите длину строки: ";
        cin >> length;

        if (length <= 0) {
            cerr << "Некорректная длина строки!" << endl;
            return "";
        }
        srand(static_cast<unsigned>(time(nullptr)));
        for (size_t i = 0; i < length; ++i) {
            result += letters[rand() % sizeof(letters)];
        }
        break;
    }
    default:
        cout << "Неверный выбор." << endl;
        return GenerateString();
    }

    cout << "Генерируемая строка: \"" << result << "\"" << endl;
    return result;
}

string GenerateString1() {
    using namespace std;
    int choice;
    cout << "Выберите способ заполнения строки: " << endl
        << "1) Из файла a.txt" << endl
        << "2) С клавиатуры" << endl
        << "3) Рандомно" << endl;
    cin >> choice;

    string result;
    switch (choice) {
    case 1: {
        ifstream file("a.txt");
        if (!file.is_open()) {
            cout << "Ошибка открытия файла!" << endl;
            return "";
        }

        getline(file, result);

        file.close();
        break;
    }
    case 2: {
        cout << "Введите строчку: " << endl;
        getline(cin.ignore(), result);
        break;
    }
    case 3: {
        const char letters[] = "10";
        size_t length;

        cout << "Введите длину строки: ";
        cin >> length;

        if (length <= 0) {
            cerr << "Некорректная длина строки!" << endl;
            return "";
        }
        srand(static_cast<unsigned>(time(nullptr)));
        for (size_t i = 0; i < length; ++i) {
            result += letters[rand() % sizeof(letters)];
        }
        break;
    }
    default:
        cout << "Неверный выбор." << endl;
        return GenerateString();
    }

    cout << "Генерируемая строка: \"" << result << "\"" << endl;
    return result;
}
