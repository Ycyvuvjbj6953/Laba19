#pragma once
#ifndef CAESAR_H
#define CAESAR_H

#include <string>

class CaesarCipher {
public:
    // Шифрование текста с заданным сдвигом
    static std::string encrypt(const std::string& text, int shift);

    // Дешифрование текста с заданным сдвигом
    static std::string decrypt(const std::string& text, int shift);


    // Генерация случайного текста
    static std::string generateRandomText(int length);

    // Чтение текста из файла
    static std::string readTextFromFile(const std::string& filename);

    // Функция решения задачи 3
    static void solveTask3();

private:
    // Сдвиг одного символа
    static char shiftChar(char c, int shift);

    // Проверка, является ли символ русской буквой
    static bool isRussianLetter(char c);

    // Проверка, является ли символ английской буквой
    static bool isEnglishLetter(char c);

    // Проверка, является ли символ буквой (русской или английской)
    static bool isLetter(char c);
};

#endif