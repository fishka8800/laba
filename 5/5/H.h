#ifndef H_H
#define H_H

#include <string>
#include <vector>
#include <cctype>
#include <fstream>

using namespace std;

vector<string> splitIntoWords(const string& s);

// Задача 1: Преобразовать слова, заменив все предыдущие вхождения последней буквы на '.'
string task1_transformWords(const vector<string>& words);

// Задача 2: Перевести строку в нижний регистр
string toLowerCase(const string& s);

// Задача 3: Проверить тип символа (1..5)
bool checkCharType(char c, int type);

// Задача 4: Выбрать символы, встречающиеся ровно один раз (без знаков препинания)
string task4_uniqueChars(const string& s);

// Задача 5: Перевести двоичное число в 14-ричную систему
string task5_binToBase14(const string& binStr);

// Задача 6: Закодировать строку в азбуку Морзе (только латиница и цифры)
string task6_morseEncode(const string& text);

// Задача 7: Преобразовать файл с примерами из p-ой в десятичную систему
void task7_convertFile(const string& FN1, const string& FN2);

void string49();

void str21();

int str22();

void str39();

void str34();

void task6_3();

void five9();

//Функция для генерации строки
string GenerateString();

string GenerateString1();

#endif // H_H