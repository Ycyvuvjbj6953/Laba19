#include "t2.h"
#include "ch.h"
#include "huffman_node.h"
#include <iostream>
#include <iomanip>
#include <queue>
#include <algorithm>
#include <sstream>
#include <random>
#include <fstream>

// Статические переменные класса: корень дерева и таблицы кодов
HuffmanNode* HuffmanCode::root = nullptr;           // Корень дерева Хаффмана
std::map<char, std::string> HuffmanCode::huffmanCodes;   // Символ -> двоичный код
std::map<std::string, char> HuffmanCode::reverseCodes;   // Двоичный код -> символ (для декодирования)

//Очистка
void HuffmanCode::clear() {
    // Рекурсивно удаляем все узлы дерева
    HuffmanNode::deleteTree(root);
    root = nullptr;
    // Очищаем таблицы кодов
    huffmanCodes.clear();
    reverseCodes.clear();
}

//Подсчёт частот
std::map<char, int> HuffmanCode::calculateFrequencies(const std::string& text) {
    std::map<char, int> freq;
    for (char c : text) freq[c]++;
    return freq;
}

//  Построение дерева Хаффмана
void HuffmanCode::buildHuffmanTree(const std::string& text) {
    clear();  // Очищаем предыдущее дерево, если было
    if (text.empty()) return;  // Пустой текст — нечего строить

    // Подсчитываем частоты символов
    auto freq = calculateFrequencies(text);

    // Компаратор для очереди с приоритетом: узел с меньшей частотой — выше
    auto cmp = [](HuffmanNode* a, HuffmanNode* b) {
        return a->getFrequency() > b->getFrequency();
        };

    // Очередь с приоритетом (min-heap): в начале узел с минимальной частотой
    std::priority_queue<HuffmanNode*, std::vector<HuffmanNode*>, decltype(cmp)> pq(cmp);

    // Создаём листья дерева для каждого символа
    for (auto& p : freq)
        pq.push(new HuffmanNode(p.first, p.second));  // Узел с символом и его частотой

    // Строим дерево: пока в очереди больше одного узла
    while (pq.size() > 1) {
        // Берём два узла с наименьшими частотами
        auto l = pq.top(); pq.pop();  // Левый потомок (меньшая частота)
        auto r = pq.top(); pq.pop();  // Правый потомок

        // Создаём родительский узел с суммой частот потомков
        pq.push(new HuffmanNode(l->getFrequency() + r->getFrequency(), l, r));
    }

    // Последний оставшийся узел — корень дерева
    root = pq.top();

    // Строим таблицу кодов, обходя дерево от корня
    buildCodeTable(root, "");
}

// Построение таблицы кодов
void HuffmanCode::buildCodeTable(HuffmanNode* node, const std::string& code) {
    if (!node) return;  // Пустой узел — выходим

    if (node->isLeaf()) {
        // Это лист — значит, это символ, запоминаем его код
        huffmanCodes[node->getSymbol()] = code;// Прямая таблица: символ -> код
        reverseCodes[code] = node->getSymbol(); // Обратная таблица: код -> символ
    }
    else {
        // Внутренний узел — идём влево (добавляем 0) и вправо (добавляем 1)
        buildCodeTable(node->getLeft(), code + "0");   // Левое ребро — бит 0
        buildCodeTable(node->getRight(), code + "1");  // Правое ребро — бит 1
    }
}

//Кодирование 
std::map<char, std::string> HuffmanCode::getCodeTable() {
    return huffmanCodes;  // Возвращаем копию таблицы кодов
}

std::string HuffmanCode::encode(const std::string& text) {
    std::string enc;
    // Заменяем каждый символ его кодом Хаффмана
    for (char c : text)
        enc += huffmanCodes[c];  // Добавляем двоичный код символа
    return enc;
}

// Декодирование
std::string HuffmanCode::decode(const std::string& text) {
    std::string dec, cur;  // dec — результат, cur — накапливаем биты
    for (char b : text) {
        cur += b;  // Добавляем очередной бит
        // Проверяем, есть ли в таблице код, равный cur
        if (reverseCodes.count(cur)) {
            dec += reverseCodes[cur];  // Нашли совпадение — добавляем символ
            cur = "";    // Сбрасываем накопленные биты
        }
    }
    return dec;
}

//  Строковое представление символа 
std::string symName(char c) {
    if (c == ' ') return "пробел";     // Пробел отображаем текстом
    if (c == '\n') return "\\n";       // Перевод строки
    return std::string("'") + c + "'"; // Остальные символы в кавычках
}

// Вывод таблицы частот
void HuffmanCode::printFrequencyTable(const std::string& text) {
    auto freq = calculateFrequencies(text);  // Получаем частоты
    int total = text.length();               // Общая длина текста

    // Сортируем по убыванию частоты
    std::vector<std::pair<char, int>> v(freq.begin(), freq.end());
    std::sort(v.begin(), v.end(), [](auto& a, auto& b) { return a.second > b.second; });

    std::cout << "\n--- ЧАСТОТЫ СИМВОЛОВ ---\n";
    std::cout << "Символ     Частота  Частость\n";
    for (auto& p : v)
        std::cout << std::setw(8) << std::left << symName(p.first)     // Символ
        << std::setw(8) << p.second   // Частота (целое)
        << std::fixed << std::setprecision(3)    // Частость = частота / длина текста
        << (double)p.second / total << std::endl;
}

// Таблица объединения частостей
void HuffmanCode::printMergeTable(const std::string& text) {
    auto freq = calculateFrequencies(text);
    int total = text.length();

    // Вычисляем частости (частота / длина текста) для каждого символа
    std::vector<double> v;
    for (auto& p : freq)
        v.push_back((double)p.second / total);

    // Сортируем по убыванию для первого столбца
    std::sort(v.begin(), v.end(), [](double a, double b) { return a > b; });

    // steps — история всех шагов объединения
    std::vector<std::vector<double>> steps;
    steps.push_back(v);  // Первый столбец: исходные частости

    // Алгоритм Хаффмана на частостях
    std::sort(v.begin(), v.end());  // Сортируем по возрастанию для объединения
    while (v.size() > 1) {
        // Берём два наименьших числа
        double sum = v[0] + v[1];
        // Удаляем их
        v.erase(v.begin(), v.begin() + 2);
        // Добавляем сумму
        v.push_back(sum);
        // Сортируем по возрастанию для следующего шага
        std::sort(v.begin(), v.end());
        // Для отображения сортируем по убыванию
        std::vector<double> col = v;
        std::sort(col.begin(), col.end(), [](double a, double b) { return a > b; });
        steps.push_back(col);
    }

    // Выводим таблицу
    std::cout << "\n=== ТАБЛИЦА ОБЪЕДИНЕНИЯ ЧАСТОСТЕЙ ===\n\n";
    // Вывод по строкам (каждая строка — одна позиция в столбцах)
    for (size_t row = 0; row < steps.size(); row++) {
        for (size_t col = 0; col < steps.size(); col++) {
            if (row < steps[col].size())
                std::cout << std::setw(10) << std::fixed << std::setprecision(3)
                << steps[col][row] << " ";
        }
        std::cout << std::endl;
    }
    std::cout << "\nДва наименьших складываются -> сумма встаёт на место по убыванию\n";
}

// Вывод таблицы кодов Хаффмана 
void HuffmanCode::printCodeTable() {
    std::cout << "\n--- ТАБЛИЦА КОДОВ ХАФФМАНА ---\n";
    // Выводим для каждого символа его код и длину кода
    for (auto& p : huffmanCodes)
        std::cout << std::setw(8) << symName(p.first)   // Символ
        << " -> " << p.second                   // Двоичный код
        << " (длина " << p.second.length() << ")" << std::endl;  // Длина кода в битах
}

//Вывод дерева Хаффмана 
void HuffmanCode::printTree() {
    if (!root) return;  // Дерево не построено

    std::cout << "\n=== ДЕРЕВО КОДИРОВАНИЯ ===\n";
    std::cout << "/-- правое (1), \\-- левое (0)\n\n";

    // Рекурсивный вывод, начиная с корня (уровень 0, не правый потомок)
    printTreeRecursive(root, 0, false, root->getFrequency());
}

void HuffmanCode::printTreeRecursive(HuffmanNode* node, int level, bool isRight, int total) {
    if (!node) return;  // Пустой узел

    // Сначала выводим правое поддерево (оно будет сверху)
    printTreeRecursive(node->getRight(), level + 1, true, total);

    // Отступ для текущего уровня
    for (int i = 0; i < level; i++)
        std::cout << "        ";

    std::string s;
    if (node->isLeaf()) {
        // Лист: символ (частость) [код]
        s = symName(node->getSymbol()) + " (" +
            std::to_string((int)((double)node->getFrequency() / total * 1000) / 1000.0) + ")"; // Например: 1 / 19 = 0.0526315789...   0.0526315789 * 1000 = 52.6315789   Отбрасываем дробную часть: 52    52 / 1000.0 = 0.052
        // Если код есть в таблице — добавляем его
        if (huffmanCodes.count(node->getSymbol()))
            s += " [" + huffmanCodes[node->getSymbol()] + "]";
    }
    else {
        // Внутренний узел: (частость) — сумма частостей потомков
        char buf[20];
        snprintf(buf, sizeof(buf), "%.3f", (double)node->getFrequency() / total);
        s = "(" + std::string(buf) + ")";
    }

    // Вывод связи: -- для корня, /-- для правого, \-- для левого
    std::cout << (level == 0 ? "-- " : (isRight ? "/-- " : "\\-- ")) << s << std::endl;

    // Затем выводим левое поддерево (оно будет снизу)
    printTreeRecursive(node->getLeft(), level + 1, false, total);
}

// Статистика сжатия 
void HuffmanCode::printCompressionStats(const std::string& text) {
    // Исходный размер: каждый символ — 8 бит 
    int orig = text.length() * 8;

    // Равномерное кодирование: log2(уникальных символов) бит на символ
    int uniq = calculateFrequencies(text).size();  // Количество уникальных символов
    int bits = 0;
    while ((1 << bits) < uniq) bits++;  // Сколько бит нужно для кодирования uniq символов
    int unif = text.length() * bits;    // Общий размер при равномерном кодировании

    // Кодирование Хаффмана: сумма длин кодов всех символов
    int huff = 0;
    for (char c : text)
        huff += huffmanCodes[c].length();  // Длина кода каждого символа

    // Вывод результатов сравнения
    std::cout << "\n--- Сравнение ---\n";
    std::cout << "всего: " << orig << " бит\n";
    std::cout << "Равномерный: " << unif << std::endl;
    std::cout << "Хаффман: " << huff;
    
}

// Генерация случайного текста
std::string HuffmanCode::generateRandomText(int n) {
    if (n <= 0 || n > 10000) return "";  // Проверка допустимой длины

    // Набор символов для генерации (русские буквы и пробел)
    std::string chars = "АБВГДЕЁЖЗИЙКЛМНОПРСТУФХЦЧШЩЪЫЬЭЮЯ абвгдеёжзийклмнопрстуфхцчшщъыьэюя";

    // Генератор случайных чисел
    std::random_device rd;
    std::mt19937 gen(rd());
    std::uniform_int_distribution<> dis(0, chars.length() - 1);

    // Генерируем строку длины n из случайных символов
    std::string s;
    s.reserve(n);
    for (int i = 0; i < n; i++)
        s += chars[dis(gen)];  // Случайный символ из набора
    return s;
}

// Чтение текста из файла 
std::string HuffmanCode::readTextFromFile(const std::string& fn) {
    std::ifstream f(fn);
    if (!f) return "";  // Файл не открылся

    // Читаем всё содержимое файла в строку
    std::stringstream ss;
    ss << f.rdbuf();
    return ss.str();
}

//  Вычисление размера при равномерном кодировании 
int HuffmanCode::calculateUniformSize(const std::string& text) {
    int u = calculateFrequencies(text).size();  // Количество уникальных символов
    int b = 0;
    while ((1 << b) < u) b++;  // Минимальное количество бит для кодирования u символов
    return text.length() * b;  // Общий размер = длина текста * бит на символ
}

//Вычисление размера при кодировании Хаффмана
int HuffmanCode::calculateHuffmanSize(const std::string& text) {
    int bits = 0;
    // Суммируем длины кодов всех символов в тексте
    for (char c : text)
        bits += huffmanCodes[c].length();
    return bits;
}


void HuffmanCode::solveTask2() {
    std::cout << "\n=== ЗАДАЧА 2: КОД ХАФФМАНА ===\n";

    std::string text;

    // Меню выбора источника текста
    std::cout << "1.Клавиатура 2.Файл 3.Тест 4.Генерация\n";

    switch (Validator::safeIntInput(1, 4, "Выбор: ")) {
    case 1:
        std::cout << "Текст: ";
        std::getline(std::cin, text);
        break;
    case 2:
        text = readTextFromFile(Validator::safeFilenameInput("Файл: "));
        break;
    case 3:
        text = "У ЁЛКИ ИГОЛКИ КОЛКИ";
        break;
    case 4:
        text = generateRandomText(Validator::safeIntInput(10, 500, "Длина: "));
        break;
    }

    // Если текст пустой — используем тестовую фразу
    if (text.empty()) text = "У ЁЛКИ ИГОЛКИ КОЛКИ";

    std::cout << "Текст: \"" << text << "\"\n";
    std::cout << "Длина: " << text.length() << " символов\n";

    // Строим дерево Хаффмана и таблицу кодов
    buildHuffmanTree(text);

    //Выводим таблицу частот символов
    printFrequencyTable(text);

    // Выводим таблицу объединения частостей (процесс построения дерева)
    printMergeTable(text);

    //Выводим итоговую таблицу кодов Хаффмана
    printCodeTable();

    // Выводим дерево кодирования графически
    printTree();

    //Кодируем и декодируем текст для проверки
    std::string enc = encode(text);  // Кодирование
    std::string dec = decode(enc);   // Декодирование

    // Вывод результатов кодирования
    std::cout << "\n--- РЕЗУЛЬТАТЫ ---\n";

    std::cout << "Закодировано: " << enc.substr(0, 100)
        << (enc.length() > 100 ? "..." : "") << std::endl;
    // Проверяем, что декодирование вернуло исходный текст
    std::cout << "Декодирование: " << (dec == text ? "УСПЕШНО" : "ОШИБКА") << std::endl;
    printCompressionStats(text);
}