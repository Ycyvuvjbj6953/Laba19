#include "t1.h"
#include "t2.h"
#include "t3.h"
#include "ch.h"
#include <iostream>
#include <limits>


void displayMainMenu() {
    std::cout << "=====================================" << std::endl;
    std::cout << "              МЕНЮ\n";
    std::cout << "=====================================" << std::endl;
    std::cout << "1. Задача 1\n";
    std::cout << "2. Задача 2\n";
    std::cout << "3. Задача 3\n";
    std::cout << "0. Выход из программы\n";
}

void displayTaskMenu(int taskNumber) {
    std::cout << "\n" << std::string(70, '-') << std::endl;
    std::cout << "ЗАДАЧА " << taskNumber << " - Выберите способ ввода данных:\n";
    std::cout << std::string(70, '-') << std::endl;
    std::cout << "1. Ввод с клавиатуры\n";
    std::cout << "2. Чтение из файла\n";
    std::cout << "3. Генерация случайных данных\n";
    std::cout << "0. Возврат в главное меню\n";
}

int main() {
    int mainChoice;
    int inputChoice;
    setlocale(LC_ALL, "RU");
    do {
        displayMainMenu();
        mainChoice = Validator::safeIntInput(0, 3, "Выберите задачу (0-3): ");

        switch (mainChoice) {
        case 1:
            HammingCode::solveTask1();
            break;

        case 2:
            HuffmanCode::solveTask2();
            break;

        case 3:
            CaesarCipher::solveTask3();
            break;

        case 0:
            std::cout << "\nВыход из программы. До свидания!\n";
            break;
        }

        if (mainChoice != 0) {
            std::cout << "\nНажмите Enter для продолжения...";
            Validator::clearInputBuffer();
            std::cin.get();
        }

    } while (mainChoice != 0);

    return 0;
}