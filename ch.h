#pragma once
#ifndef CH_H
#define CH_H

#include <string>
#include <limits>

class Validator {
public:
    // Проверяет, является ли строка двоичным числом
    static bool isBinaryString(const std::string& str);

    // Проверяет, является ли строка целым числом
    static bool isIntegerString(const std::string& str);

    // Безопасный ввод целого числа в заданном диапазоне
    static int safeIntInput(int min, int max, const std::string& prompt = "");

    // Безопасный ввод двоичной строки
    static std::string safeBinaryInput(const std::string& prompt = "");

    // Безопасный ввод имени файла
    static std::string safeFilenameInput(const std::string& prompt = "");

    // Очищает буфер ввода
    static void clearInputBuffer();

    // Проверяет, что строка не пустая
    static bool isNotEmpty(const std::string& str);

    // Проверяет длину строки в заданном диапазоне
    static bool isLengthInRange(const std::string& str, size_t minLen, size_t maxLen);

    // Удаляет все пробельные символы из строки
    static std::string removeWhitespace(const std::string& str);
};

#endif // VALIDATOR_H