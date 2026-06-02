#include "huffman_node.h"
#include <string>

//  Конструкторы

// Конструктор листа (с символом)
HuffmanNode::HuffmanNode(char s, int f)
    : symbol(s), frequency(f), left(nullptr), right(nullptr) {
}

// Конструктор внутреннего узла (без символа)
HuffmanNode::HuffmanNode(int f, HuffmanNode* l, HuffmanNode* r)
    : symbol('\0'), frequency(f), left(l), right(r) {
}

//Деструктор 

HuffmanNode::~HuffmanNode() {
    // Не удаляем потомков здесь, чтобы избежать рекурсивного вызова деструкторов
    // Удаление дерева делается через статический метод deleteTree()
}

//  Геттеры 

char HuffmanNode::getSymbol() const {
    return symbol;
}

int HuffmanNode::getFrequency() const {
    return frequency;
}

HuffmanNode* HuffmanNode::getLeft() const {
    return left;
}

HuffmanNode* HuffmanNode::getRight() const {
    return right;
}

//Сеттеры 

void HuffmanNode::setLeft(HuffmanNode* node) {
    left = node;
}

void HuffmanNode::setRight(HuffmanNode* node) {
    right = node;
}

// Проверка на лист

bool HuffmanNode::isLeaf() const {
    return (left == nullptr && right == nullptr);
}

// Строковое представление

std::string HuffmanNode::toString() const {
    if (isLeaf()) {
        std::string display;
        if (symbol == ' ') {
            display = "пробел";
        }
        else if (symbol == '\n') {
            display = "\\n";
        }
        else if (symbol == '\t') {
            display = "\\t";
        }
        else {
            display = "'" + std::string(1, symbol) + "'";
        }
        return display + " (" + std::to_string(frequency) + ")";
    }
    else {
        return "(" + std::to_string(frequency) + ")";
    }
}

// Рекурсивное удаление дерева

void HuffmanNode::deleteTree(HuffmanNode* root) {
    if (root == nullptr) return;

    // Рекурсивно удаляем потомков
    deleteTree(root->left);
    deleteTree(root->right);

    // Удаляем сам узел
    delete root;
}