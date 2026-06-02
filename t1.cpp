#include "t1.h"
#include "ch.h"
#include <iostream>
#include <iomanip>
#include <cmath>
#include <algorithm>
#include <sstream>
#include <random>
#include <fstream>

// Проверяет, является ли число степенью двойки
// Степени двойки: 1, 2, 4, 8, 16... — это позиции контрольных битов 
bool HammingCode::isPowerOfTwo(int n) {
    
    return (n > 0) && ((n & (n - 1)) == 0);
}

// Вычисляет, сколько контрольных битов нужно для сообщения длины messageLength
int HammingCode::calculateControlBits(int messageLength) {
    int k = 0; // колво конрт битов
    // Формула: 2^k >= m + k + 1, где m — длина сообщения
    // Увеличиваем k, пока условие не выполнится
    while ((1 << k) < messageLength + k + 1) { //пока битов недостаточно
        k++; //увеличиваем кол во контр битов
    }
    return k;
}

//создание мн-во Vi
std::vector<std::vector<int>> HammingCode::getParityMasks(int totalBits) {
    std::vector<std::vector<int>> masks;//массив множеств

    // step принимает значения 1, 2, 4, 8... (степени двойки) то есть при step=1 создается мн-во V1
    for (int step = 1; step <= totalBits; step *= 2) {
        std::vector<int> mask; //тек множество
        // Начинаем с позиции step, идём с шагом 2*step
        for (int i = step; i <= totalBits; i += 2 * step) {
            // Берём step позиций подряд
            for (int j = 0; j < step && (i + j) <= totalBits; j++) {
                mask.push_back(i + j); //добавляем позицию
            }
        }
        masks.push_back(mask);//сохраняем мн-во
    }
    return masks;
}

//Вычисление контр суммы
char HammingCode::calculateParity(const std::string& code,
    const std::vector<int>& positions) {
    int count = 0; //кол-во едениц
    // Считаем количество единиц в позициях из списка
    for (int pos : positions) {
        // Проверяем, что позиция в допустимом диапазоне и бит равен '1'
        if (pos > 0 && pos <= static_cast<int>(code.length()) && code[pos - 1] == '1') {
            count++;
        }
    }
    // Если количество единиц чётное — возвращаем '0', иначе '1'
    return (count % 2 == 0) ? '0' : '1';
}


// Вычисляет синдром — номер ошибочного бита (0 если ошибок нет)
int HammingCode::calculateSyndrome(const std::string& code) {
    int totalBits = code.length(); //дллина кода
    int syndrome = 0; //синдром ошибки
    auto masks = getParityMasks(totalBits); //получаем мн-ва 

    // Проверяем каждую контрольную сумму
    for (size_t i = 0; i < masks.size(); i++) {
        // Если контрольная сумма не равна 0 
        if (calculateParity(code, masks[i]) == '1') {
            syndrome += (1 << i);// добавляем степень двойки к синдрому
        }
    }
    return syndrome;  // 0 — ошибок нет, иначе — номер ошибочного бита
}

// Исправляет одиночную ошибку в коде по известному синдрому
std::string HammingCode::correctError(const std::string& code, int syndrome) {
    // Если синдром 0 или выходит за границы — ошибок нет, возвращаем как есть
    if (syndrome == 0 || syndrome > static_cast<int>(code.length())) {
        return code;
    }

    std::string corrected = code;
    // Инвертируем бит в позиции syndrome 
    corrected[syndrome - 1] = (corrected[syndrome - 1] == '0') ? '1' : '0';
    return corrected;
}

// Извлекает исходное сообщение из кода Хемминга (удаляет контрольные биты)
std::string HammingCode::extractMessage(const std::string& code) {
    std::string message; //сообщение
    // Проходим по всем позициям, пропускаем степени двойки (контрольные биты)
    for (int i = 1; i <= static_cast<int>(code.length()); i++) {
        if (!isPowerOfTwo(i)) { //если это инф бит 
            message += code[i - 1]; //добавляем его
        }
    }
    return message; //возвращаем соо
}

// Вносит одиночную ошибку в указанную позицию (инвертирует бит)
std::string HammingCode::introduceError(const std::string& code, int position) {
    // Проверка корректности позиции
    if (position < 1 || position > static_cast<int>(code.length())) {
        return code; //если позиция неправильная
    }

    std::string errorCode = code; //копируем код
    //Меняем бит: 0 -> 1, 1 -> 0
    errorCode[position - 1] = (errorCode[position - 1] == '0') ? '1' : '0';
    return errorCode; //возвращем код с ошибкой
}

void HammingCode::solveTask1() {
    // Заголовок задачи
    std::cout << "\nЗАДАЧА 1: КОД ХЕММИНГА (обнаружение и исправление одиночной ошибки)\n";

    std::string message;

    // Меню выбора способа ввода исходного сообщения
    std::cout << "\nВыберите способ ввода сообщения:\n";
    std::cout << "1. Ввод с клавиатуры\n";
    std::cout << "2. Чтение из файла\n";
    std::cout << "3. Генерация случайного сообщения\n";
    std::cout << "4. Пример из задания: 1001\n";

    int choice = Validator::safeIntInput(1, 4, "Ваш выбор: ");

    switch (choice) {
    case 1:
        // Ввод двоичного сообщения с клавиатуры
        std::cout << "\nВВОД С КЛАВИАТУРЫ\n";
        message = Validator::safeBinaryInput("Введите двоичное сообщение (только 0 и 1): ");
        break;

    case 2: {
        // Чтение сообщения из файла
        std::cout << "\nЧТЕНИЕ ИЗ ФАЙЛА\n";
        std::string filename = Validator::safeFilenameInput("Введите имя файла: ");
        std::ifstream file(filename);
        if (file.is_open()) {
            std::getline(file, message);
            message = Validator::removeWhitespace(message);  // Удаляем пробелы
            if (!Validator::isBinaryString(message)) message = "1001";  // Если не двоичное — пример
        }
        else {
            message = "001000";  // Если файл не открылся — используем пример
        }
        std::cout << "Сообщение: " << message << std::endl;
        break;
    }

    case 3: {
        // Генерация случайного двоичного сообщения
        std::cout << "\nГЕНЕРАЦИЯ СЛУЧАЙНОГО СООБЩЕНИЯ\n";
        int length = Validator::safeIntInput(2, 100, "Введите длину сообщения (2-100): ");
        std::random_device rd;
        std::mt19937 gen(rd());
        std::uniform_int_distribution<> dis(0, 1);
        message.reserve(length);
        for (int i = 0; i < length; i++) {
            message += (dis(gen) == 0 ? '0' : '1');  // Случайный бит 0 или 1
        }
        std::cout << "Сгенерированное сообщение: " << message << std::endl;
        break;
    }

    case 4:
        // Готовый пример из задания
        std::cout << "\nПРИМЕР ИЗ ЗАДАНИЯ\n";
        message = "1001";
        std::cout << "Исходное слово alpha = " << message << std::endl;
        break;
    }

    // Определяем параметры кода
    int m = message.length(); // Длина сообщения
    int k = calculateControlBits(m);// Количество контрольных битов
    int totalBits = m + k;   // Общая длина кодового слова

    std::cout << "\n ПАРАМЕТРЫ КОДА\n";
    std::cout << "Длина сообщения m = " << m << std::endl;
    std::cout << "Количество контрольных битов k = " << k
        << " (вычислено из формулы 2^k >= m + k + 1)" << std::endl;
    std::cout << "Общая длина кода n = " << totalBits << std::endl;

    std::cout << "\n СТРУКТУРА КОДА И МНОЖЕСТВА Vi\n";

    // Создаём код с данными (контрольные биты пока нули, вычислим позже)
    std::string code(totalBits, '0');
    int dataIndex = 0;
    for (int i = 1; i <= totalBits; i++) {
        if (!isPowerOfTwo(i)) {
            code[i - 1] = message[dataIndex++];
        }
    }

    // Показываем множества Vi — какие позиции проверяет каждый контрольный бит
    auto masks = getParityMasks(totalBits);
    std::cout << "\nМножества Vi (позиции, проверяемые контрольными битами):\n";
    for (size_t i = 0; i < masks.size(); i++) {
        std::cout << "V" << (1 << i) << " = {";
        for (size_t j = 0; j < masks[i].size(); j++) {
            std::cout << masks[i][j];
            if (j < masks[i].size() - 1) std::cout << ", ";
        }
        std::cout << "}" << std::endl;
    }

    // Показываем 
    std::cout << "\nРазложение номеров информационных разрядов по степеням двойки:\n";
    for (int i = 1; i <= totalBits; i++) {
        if (!isPowerOfTwo(i)) {  // Только информационные разряды
            std::cout << i << " = ";
            bool first = true;
            // Раскладываем число на сумму степеней двойки
            for (int j = 0; (1 << j) <= i; j++) {
                if (i & (1 << j)) {
                    if (!first) std::cout << " + ";
                    std::cout << (1 << j);
                    first = false;
                }
            }
            std::cout << std::endl;
        }
    }

    // Показываем распределение позиций: K — контрольный бит, d — бит данных
    std::cout << "\nРаспределение позиций в коде:\n";
    std::cout << "Позиция:  ";
    for (int i = 1; i <= totalBits; i++) std::cout << std::setw(3) << i;
    std::cout << "\nТип:      ";
    for (int i = 1; i <= totalBits; i++)
        std::cout << std::setw(3) << (isPowerOfTwo(i) ? "K" : "d");
    std::cout << "\nГде: K — контрольный бит, d — бит данных" << std::endl;

    std::cout << "\n ВЫЧИСЛЕНИЕ КОНТРОЛЬНЫХ БИТОВ\n";

    for (size_t i = 0; i < masks.size(); i++) {
        int parityPos = (1 << i) - 1;  // Позиция контрольного бита

        std::cout << "\nВычисление P" << (1 << i) << " (будет записан в позицию "
            << (parityPos + 1) << "):\n";

        // Показываем, какие позиции участвуют в вычислении
        std::cout << "Проверяемые позиции: ";
        for (size_t j = 0; j < masks[i].size(); j++) {
            std::cout << masks[i][j];
            if (j < masks[i].size() - 1) std::cout << ", ";
        }
        std::cout << std::endl;

        // Показываем значения битов и операцию мод 2
        std::cout << "Значения битов: ";
        for (size_t j = 0; j < masks[i].size(); j++) {
            std::cout << code[masks[i][j] - 1];
            if (j < masks[i].size() - 1) std::cout << " (cумма по мод 2) ";
        }

        // Вычисляем бит чётности и записываем в код
        char parity = calculateParity(code, masks[i]);
        code[parityPos] = parity;
        std::cout << " = " << parity << "  (сумма по модулю 2)" << std::endl;
    }

    // Показываем итоговый код Хемминга
    std::cout << "\nИТОГОВЫЙ КОД ХЕММИНГА:\n";
    std::cout << "Позиция:  ";
    for (int i = 1; i <= totalBits; i++) std::cout << std::setw(3) << i;
    std::cout << "\nКод:      ";
    for (int i = 0; i < totalBits; i++) std::cout << std::setw(3) << code[i];
    std::cout << "\nТип:      ";
    for (int i = 1; i <= totalBits; i++)
        std::cout << std::setw(3) << (isPowerOfTwo(i) ? "K" : "d");
    std::cout << "\n\nЗакодированное сообщение: " << code << std::endl;

    //Имитация одиночной ошибки
    std::cout << "\n ИМИТАЦИЯ ОШИБКИ\n";
    std::cout << "Введите номер бита (от 1 до " << totalBits
        << "), в котором нужно имитировать ошибку.\n";
    std::cout << "В этой позиции бит будет инвертирован: 0 станет 1, 1 станет 0.\n";

    int errorPosition = Validator::safeIntInput(1, totalBits,
        "Номер бита для ошибки (1-" + std::to_string(totalBits) + "): ");

    // Вносим ошибку в указанную позицию
    std::string corruptedCode = introduceError(code, errorPosition);

    // Показываем исходный и повреждённый код
    std::cout << "\nИсходный код (без ошибок):        ";
    for (int i = 0; i < totalBits; i++) std::cout << code[i] << " ";
    std::cout << "\nКод с ошибкой (инвертирован бит " << errorPosition << "): ";
    for (int i = 0; i < totalBits; i++) {
        std::cout << corruptedCode[i] << " ";
        if (i == errorPosition - 1) std::cout << "<-- ошибка здесь";
    }
    std::cout << std::endl;

    // Вычисление синдрома и определение позиции ошибки
    std::cout << "\nВЫЧИСЛЕНИЕ СИНДРОМА И ОПРЕДЕЛЕНИЕ ПОЗИЦИИ ОШИБКИ\n";
    std::cout << "Синдром вычисляется как сумма номеров контрольных сумм, отличных от нуля.\n";

    std::cout << "\nВычисление контрольных сумм:\n";
    int syndrome = 0;
    for (size_t i = 0; i < masks.size(); i++) {
        char parity = calculateParity(corruptedCode, masks[i]);

        // Показываем вычисление каждой контрольной суммы
        std::cout << "S" << (1 << i) << " = ";
        for (size_t j = 0; j < masks[i].size(); j++) {
            std::cout << corruptedCode[masks[i][j] - 1];
            if (j < masks[i].size() - 1) std::cout << " (mod 2) ";
        }
        std::cout << " = " << parity;

        // Если контрольная сумма не равна 0, добавляем её номер к синдрому
        if (parity == '1') {
            syndrome += (1 << i);
            std::cout << "  -> не равно 0, добавляем " << (1 << i) << " к синдрому";
        }
        else {
            std::cout << "  -> равно 0";
        }
        std::cout << std::endl;
    }

    std::cout << "\nСиндром (десятичное число): " << syndrome << std::endl;

    if (syndrome > 0) {
        // Показываем синдром в двоичном виде
        std::cout << "Синдром в двоичном виде: ";
        for (int i = k - 1; i >= 0; i--) {
            std::cout << ((syndrome >> i) & 1);
        }
        std::cout << std::endl;

        // Выводим результат определения ошибки
        std::cout << "\nРЕЗУЛЬТАТ ОПРЕДЕЛЕНИЯ ОШИБКИ:\n";
        std::cout << "Синдром = " << syndrome << ", следовательно, ошибка произошла в бите №"
            << syndrome << std::endl;

        // Сравниваем с реальной позицией ошибки
        if (syndrome == errorPosition) {
            std::cout << "Ошибка определена ВЕРНО! (внесена в позицию " << errorPosition
                << ", обнаружена в позиции " << syndrome << ")" << std::endl;
        }
        else {
            std::cout << "Ошибка определена НЕВЕРНО! (внесена в позицию " << errorPosition
                << ", обнаружена в позиции " << syndrome << ")" << std::endl;
        }

        // Исправляем ошибку, инвертируя бит в найденной позиции
        std::string correctedCode = correctError(corruptedCode, syndrome);
        std::cout << "\nИсправленный код:                  ";
        for (int i = 0; i < totalBits; i++) std::cout << correctedCode[i] << " ";
        std::cout << "\nИсходный код (для сравнения):      ";
        for (int i = 0; i < totalBits; i++) std::cout << code[i] << " ";
        std::cout << "\nКод исправлен успешно: " << (correctedCode == code ? "ДА" : "НЕТ") << std::endl;

        // Извлекаем исходное сообщение из исправленного кода
        std::string decodedMessage = extractMessage(correctedCode);
        std::cout << "\nИсходное сообщение:     " << message << std::endl;
        std::cout << "Декодированное сообщение: " << decodedMessage << std::endl;
        std::cout << "Сообщение восстановлено успешно: "
            << (decodedMessage == message ? "ДА" : "НЕТ") << std::endl;
    }
    else {
        // Синдром равен 0 — ошибок нет
        std::cout << "\nРЕЗУЛЬТАТ: Синдром = 0, ошибок не обнаружено.\n";
        std::cout << "Все контрольные суммы равны нулю — код передан без искажений.\n";
    }
}