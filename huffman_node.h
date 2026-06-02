#pragma once
#ifndef HUFFMAN_NODE_H
#define HUFFMAN_NODE_H

#include <string>

class HuffmanNode {
private:
    char symbol;        // Символ (для листа)
    int frequency;      // Частота
    HuffmanNode* left;  // Левый потомок
    HuffmanNode* right; // Правый потомок

public:
    // Конструктор для листа (с символом)
    HuffmanNode(char s, int f);

    // Конструктор для внутреннего узла (без символа)
    HuffmanNode(int f, HuffmanNode* l, HuffmanNode* r);

    // Деструктор
    ~HuffmanNode();

    // Геттеры
    char getSymbol() const;
    int getFrequency() const;
    HuffmanNode* getLeft() const;
    HuffmanNode* getRight() const;

    // Сеттеры
    void setLeft(HuffmanNode* node);
    void setRight(HuffmanNode* node);

    // Проверка, является ли узел листом
    bool isLeaf() const;

    // Строковое представление узла
    std::string toString() const;

    // Рекурсивное удаление дерева
    static void deleteTree(HuffmanNode* root);
};

#endif