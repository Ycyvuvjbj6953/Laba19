#ifndef T1_H
#define T1_H

#include <string>
#include <vector>

class HammingCode {
public:
   
    // Вычисляет синдром ошибки (0 - ошибок нет)
    static int calculateSyndrome(const std::string& code);

    // Исправляет одиночную ошибку по синдрому
    static std::string correctError(const std::string& code, int syndrome);

    // Извлекает исходное сообщение из кода Хемминга
    static std::string extractMessage(const std::string& code);

    // Вносит ошибку в указанную позицию (начиная с 1)
    static std::string introduceError(const std::string& code, int position);

    // Функция решения задачи 1 (меню, ввод, расчёт, имитация ошибки)
    static void solveTask1();

private:
    // Проверяет, является ли позиция степенью двойки (контрольный бит)
    static bool isPowerOfTwo(int n);

    // Вычисляет бит чётности для заданных позиций
    static char calculateParity(const std::string& code, const std::vector<int>& positions);

    // Возвращает маски проверяемых позиций для каждого контрольного бита
    static std::vector<std::vector<int>> getParityMasks(int totalBits);

    // Вычисляет необходимое количество контрольных битов
    static int calculateControlBits(int messageLength);
};

#endif