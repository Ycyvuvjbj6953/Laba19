#ifndef T2_H
#define T2_H

#include <string>
#include <vector>
#include <map>

class HuffmanNode;

class HuffmanCode {
public:
    // Построить дерево Хаффмана
    static void buildHuffmanTree(const std::string& text);

    // Получить таблицу кодов
    static std::map<char, std::string> getCodeTable();

    // Закодировать текст
    static std::string encode(const std::string& text);

    // Декодировать текст
    static std::string decode(const std::string& encodedText);

    // Вывести дерево
    static void printTree();

    // Вывести таблицу кодов
    static void printCodeTable();

    // Вывести таблицу частот
    static void printFrequencyTable(const std::string& text);

    // Вывести таблицу объединения частостей
    static void printMergeTable(const std::string& text);

    // Вычислить размер при равномерном кодировании
    static int calculateUniformSize(const std::string& text);

    // Вычислить размер при кодировании Хаффмана
    static int calculateHuffmanSize(const std::string& text);

    // Вывести статистику сжатия
    static void printCompressionStats(const std::string& text);

    // Очистить дерево и таблицы
    static void clear();

    // Генерация случайного текста
    static std::string generateRandomText(int length);

    // Чтение текста из файла
    static std::string readTextFromFile(const std::string& filename);

    // Функция решения задачи 2
    static void solveTask2();

private:
    static HuffmanNode* root;
    static std::map<char, std::string> huffmanCodes;
    static std::map<std::string, char> reverseCodes;

    // Построить таблицу кодов из дерева
    static void buildCodeTable(HuffmanNode* node, const std::string& code);

    // Подсчитать частоты символов
    static std::map<char, int> calculateFrequencies(const std::string& text);

    // Рекурсивный вывод дерева
    static void printTreeRecursive(HuffmanNode* node, int level, bool isRight, int totalChars);
};

#endif