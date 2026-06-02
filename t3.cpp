#include "t3.h"
#include "ch.h"
#include <iostream>
#include <iomanip>
#include <fstream>
#include <sstream>
#include <random>
#include <cctype>

// Проверка символов 
bool CaesarCipher::isRussianLetter(char c) {
    const std::string RUS_UPPER = "АБВГДЕЖЗИЙКЛМНОПРСТУФХЦЧШЩЪЫЬЭЮЯ";
    const std::string RUS_LOWER = "абвгдежзийклмнопрстуфхцчшщъыьэюя";
    // Просто перебираем все буквы алфавита, пока не найдём нужную ак огда нашли — запоминаем её индекс i
    for (size_t i = 0; i < RUS_UPPER.length(); i++) {
        if (RUS_UPPER[i] == c) return true;
    }
    for (size_t i = 0; i < RUS_LOWER.length(); i++) {
        if (RUS_LOWER[i] == c) return true;
    }
    return false;
}

bool CaesarCipher::isEnglishLetter(char c) {
    const std::string ENG_UPPER = "ABCDEFGHIJKLMNOPQRSTUVWXYZ";
    const std::string ENG_LOWER = "abcdefghijklmnopqrstuvwxyz";

    for (size_t i = 0; i < ENG_UPPER.length(); i++) {
        if (ENG_UPPER[i] == c) return true;
    }
    for (size_t i = 0; i < ENG_LOWER.length(); i++) {
        if (ENG_LOWER[i] == c) return true;
    }
    return false;
}

bool CaesarCipher::isLetter(char c) {
    return isRussianLetter(c) || isEnglishLetter(c);
}

// Сдвиг символа 
char CaesarCipher::shiftChar(char c, int shift) {
    // Английский алфавит
    const std::string ENG_UPPER = "ABCDEFGHIJKLMNOPQRSTUVWXYZ";
    const std::string ENG_LOWER = "abcdefghijklmnopqrstuvwxyz";

    // Русский алфавит (без Ё, 32 буквы)
    const std::string RUS_UPPER = "АБВГДЕЖЗИЙКЛМНОПРСТУФХЦЧШЩЪЫЬЭЮЯ";
    const std::string RUS_LOWER = "абвгдежзийклмнопрстуфхцчшщъыьэюя";

    // Английские буквы
    if (isEnglishLetter(c)) {
        int engShift = shift % 26;
        if (engShift < 0) engShift += 26;

        for (size_t i = 0; i < ENG_UPPER.length(); i++) { //Перебираем все буквы заглавного алфавита.  i идёт от 0 до 25
            if (ENG_UPPER[i] == c) {//Сравниваем: буква из алфавита на позиции i совпадает с нашей буквой
                return ENG_UPPER[(i + engShift) % 26];//Вычисляем новую позицию и возвращаем новую букву.
            }
        }
        for (size_t i = 0; i < ENG_LOWER.length(); i++) {
            if (ENG_LOWER[i] == c) {
                return ENG_LOWER[(i + engShift) % 26];
            }
        }
    }

    // Русские буквы
    if (isRussianLetter(c)) {
        int rusShift = shift % 32;// берём остаток от деления на 32
        if (rusShift < 0) rusShift += 32;// если отрицательный — делаем положительным

        // Ё и ё не шифруем, возвращаем как есть
        if (c == 'Ё' || c == 'ё') {
            return c;
        }

        for (size_t i = 0; i < RUS_UPPER.length(); i++) {
            if (RUS_UPPER[i] == c) {
                return RUS_UPPER[(i + rusShift) % 32];
            }
        }
        for (size_t i = 0; i < RUS_LOWER.length(); i++) {
            if (RUS_LOWER[i] == c) {
                return RUS_LOWER[(i + rusShift) % 32];
            }
        }
    }

    return c;
}

// Шифрование 
std::string CaesarCipher::encrypt(const std::string& text, int shift) {
    std::string result; //создаем пустую  строку

    for (char c : text) { //цикл по каждому символу строки text
        if (isLetter(c)) { //делаем проверку: является ли символ буквой
            result += shiftChar(c, shift); //если это буква — шифруем её
        }
        else {
            result += c; //если это не буква — оставляем символ без изменений
        }
    }

    return result;
}

// Дешифрование
std::string CaesarCipher::decrypt(const std::string& text, int shift) {
    // Дешифрование — это шифрование с обратным сдвигом
    return encrypt(text, -shift);
}



//  Генерация случайного текста 
std::string CaesarCipher::generateRandomText(int length) {
    if (length <= 0 || length > 10000) {
        return "";
    }

    const std::string charset = "АБВГДЕЁЖЗИЙКЛМНОПРСТУФХЦЧШЩЪЫЬЭЮЯ "
        "абвгдеёжзийклмнопрстуфхцчшщъыьэюя"
        "ABCDEFGHIJKLMNOPQRSTUVWXYZ "
        "abcdefghijklmnopqrstuvwxyz";

    std::random_device rd;
    std::mt19937 gen(rd());
    std::uniform_int_distribution<> dis(0, charset.length() - 1);

    std::string text;
    text.reserve(length);
    for (int i = 0; i < length; i++) {
        text += charset[dis(gen)];
    }
    return text;
}

// Чтение из файла 

std::string CaesarCipher::readTextFromFile(const std::string& filename) {
    std::ifstream file(filename);

    if (!file.is_open()) {
        return "";
    }

    std::stringstream buffer;
    buffer << file.rdbuf();
    std::string text = buffer.str();
    file.close();

    if (text.empty()) {
        return "";
    }

    return text;
}

void CaesarCipher::solveTask3() {
    std::cout << "\n" << std::string(70, '=') << std::endl;
    std::cout << "ЗАДАЧА 3: ШИФР ЦЕЗАРЯ\n";
    std::cout << std::string(70, '=') << std::endl;

    std::string text;
    int shift = 0;
    int mode;

    // Выбор режима
    std::cout << "\nВыберите режим работы:\n";
    std::cout << "1. Шифрование текста\n";
    std::cout << "2. Дешифрование текста (с известным сдвигом)\n";

    mode = Validator::safeIntInput(1, 3, "Ваш выбор: ");

    // Выбор способа ввода текста
    std::cout << "\nВыберите способ ввода текста:\n";
    std::cout << "1. Ввод с клавиатуры\n";
    std::cout << "2. Чтение из файла\n";
    std::cout << "3. Генерация случайного текста\n";

    int inputChoice = Validator::safeIntInput(1, 3, "Ваш выбор: ");

    switch (inputChoice) {
    case 1: {
        std::cout << "\n--- ВВОД С КЛАВИАТУРЫ ---\n";
        std::cout << "Введите текст: ";
        std::getline(std::cin, text);
        if (text.empty()) {
            std::cout << "Текст не может быть пустым. Использую пример.\n";
            text = "Hello World! Привет Мир!";
        }
        break;
    }
    case 2: {
        std::cout << "\n--- ЧТЕНИЕ ИЗ ФАЙЛА ---\n";
        std::string filename = Validator::safeFilenameInput("Введите имя файла: ");
        text = readTextFromFile(filename);
        if (text.empty()) {
            std::cout << "Ошибка чтения файла. Использую пример.\n";
            text = "Hello World! Привет Мир!";
        }
        break;
    }
    case 3: {
        std::cout << "\n--- ГЕНЕРАЦИЯ СЛУЧАЙНОГО ТЕКСТА ---\n";
        int length = Validator::safeIntInput(10, 500, "Введите длину текста (10-500): ");
        text = generateRandomText(length);
        std::cout << "Сгенерированный текст: \"" << text << "\"" << std::endl;
        break;
    }
    }

    std::cout << "\nИсходный текст: \"" << text << "\"" << std::endl;
    std::cout << "Длина текста: " << text.length() << " символов" << std::endl;

    // Подсчёт букв
    int letterCount = 0;
    for (char c : text) {
        if (isLetter(c)) letterCount++;
    }
    std::cout << "Из них букв: " << letterCount << std::endl;

    switch (mode) {
    case 1: {
        // Шифрование
        std::cout << "\n" << std::string(70, '-') << std::endl;
        std::cout << "ШИФРОВАНИЕ\n";
        std::cout << std::string(70, '-') << std::endl;

        shift = Validator::safeIntInput(1, 32, "Введите сдвиг (1-32): ");

        std::string encrypted = encrypt(text, shift);

        std::cout << "\nИсходный текст:     \"" << text << "\"" << std::endl;
        std::cout << "Сдвиг:              " << shift << std::endl;
        std::cout << "Зашифрованный текст: \"" << encrypted << "\"" << std::endl;

        // Показываем таблицу сдвигов для каждого символа
        if (text.length() <= 50) {
            std::cout << "\nПосимвольное шифрование:\n";
            std::cout << "Символ:  ";
            for (char c : text) {
                std::cout << std::setw(3) << c;
            }
            std::cout << std::endl;
            std::cout << "Шифр:    ";
            for (char c : text) {
                if (isLetter(c)) {
                    std::cout << std::setw(3) << shiftChar(c, shift);
                }
                else {
                    std::cout << std::setw(3) << c;
                }
            }
            std::cout << std::endl;
        }
        break;
    }

    case 2: {
        // Дешифрование с известным сдвигом
        std::cout << "\n" << std::string(70, '-') << std::endl;
        std::cout << "ДЕШИФРОВАНИЕ\n";
        std::cout << std::string(70, '-') << std::endl;

        shift = Validator::safeIntInput(1, 32, "Введите сдвиг для расшифровки (1-32): ");

        std::string decrypted = decrypt(text, shift);

        std::cout << "\nЗашифрованный текст: \"" << text << "\"" << std::endl;
        std::cout << "Сдвиг:               " << shift << std::endl;
        std::cout << "Расшифрованный текст: \"" << decrypted << "\"" << std::endl;
        break;
    }
    }
}