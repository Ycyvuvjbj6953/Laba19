#include "ch.h"
#include <iostream>
#include <algorithm>
#include <cctype>
#include <stdexcept>

bool Validator::isBinaryString(const std::string& str) {
    if (str.empty()) {
        return false;
    }
    return std::all_of(str.begin(), str.end(),
        [](char c) { return c == '0' || c == '1'; });
}

bool Validator::isIntegerString(const std::string& str) {
    if (str.empty()) {
        return false;
    }

    size_t startPos = 0;
    if (str[0] == '-') {
        return false; // Не принимаем отрицательные числа
    }

    return std::all_of(str.begin() + startPos, str.end(),
        [](char c) { return std::isdigit(c); });
}

void Validator::clearInputBuffer() {
    std::cin.clear();
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
}

int Validator::safeIntInput(int min, int max, const std::string& prompt) {
    int number;
    std::string input;

    while (true) {
        if (!prompt.empty()) {
            std::cout << prompt;
        }
        std::getline(std::cin, input);

        // Проверка на пустой ввод
        if (!isNotEmpty(input)) {
            std::cout << "Ошибка: ввод не может быть пустым. Повторите.\n";
            continue;
        }

        // Проверка на наличие только цифр
        if (!isIntegerString(input)) {
            std::cout << "Ошибка: введите только цифры. Повторите.\n";
            continue;
        }

        // Преобразование строки в число
        try {
            number = std::stoi(input);
        }
        catch (const std::exception&) {
            std::cout << "Ошибка: число слишком большое. Повторите.\n";
            continue;
        }

        // Проверка диапазона
        if (number < min || number > max) {
            std::cout << "Ошибка: число должно быть от " << min << " до " << max
                << ". Повторите.\n";
            continue;
        }

        return number;
    }
}

std::string Validator::safeBinaryInput(const std::string& prompt) {
    std::string message;

    while (true) {
        if (!prompt.empty()) {
            std::cout << prompt;
        }
        std::getline(std::cin, message);

        // Удаляем пробелы
        message = removeWhitespace(message);

        // Проверки
        if (!isNotEmpty(message)) {
            std::cout << "Ошибка: сообщение не может быть пустым. Повторите.\n";
            continue;
        }

        if (!isBinaryString(message)) {
            std::cout << "Ошибка: сообщение должно содержать только символы '0' и '1'. "
                << "Повторите.\n";
            continue;
        }

        if (!isLengthInRange(message, 2, 1000)) {
            std::cout << "Ошибка: сообщение должно содержать от 2 до 1000 бит. "
                << "Повторите.\n";
            continue;
        }

        break;
    }

    return message;
}

std::string Validator::safeFilenameInput(const std::string& prompt) {
    std::string filename;

    while (true) {
        if (!prompt.empty()) {
            std::cout << prompt;
        }
        std::getline(std::cin, filename);

        // Удаляем пробелы в начале и конце
        filename.erase(0, filename.find_first_not_of(" \t\n\r\f\v"));
        filename.erase(filename.find_last_not_of(" \t\n\r\f\v") + 1);

        if (!isNotEmpty(filename)) {
            std::cout << "Ошибка: имя файла не может быть пустым. Повторите.\n";
            continue;
        }

        if (filename.length() > 255) {
            std::cout << "Ошибка: имя файла слишком длинное. Повторите.\n";
            continue;
        }

        break;
    }

    return filename;
}

bool Validator::isNotEmpty(const std::string& str) {
    return !str.empty();
}

bool Validator::isLengthInRange(const std::string& str, size_t minLen, size_t maxLen) {
    return str.length() >= minLen && str.length() <= maxLen;
}

std::string Validator::removeWhitespace(const std::string& str) {
    std::string result = str; 
    result.erase(std::remove_if(result.begin(), result.end(),
        [](unsigned char c) { return std::isspace(c); }),
        result.end());
    return result;
} 