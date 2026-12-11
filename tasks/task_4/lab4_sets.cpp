#include <iostream>
#include <set>
#ifdef _WIN32
#include <windows.h>
#endif

const int LIMIT = 0;   // искомые элементы должны быть меньше LIMIT

// Ввод множества: сначала количество элементов, затем сами элементы
bool readSet(std::set<int>* s) {
    int n;
    if (!(std::cin >> n) || n < 0) {
        return false;
    }
    s->clear();
    for (int i = 0; i < n; ++i) {
        int x;
        if (!(std::cin >> x)) {
            return false;
        }
        s->insert(x);   // повторяющиеся элементы множество отбрасывает само
    }
    return true;
}

// В result попадают элементы, которые есть только в B и меньше LIMIT
void onlyInBNegative(const std::set<int>* a, const std::set<int>* b,
                     std::set<int>* result) {
    result->clear();
    for (int x : *b) {
        if (x < LIMIT && a->count(x) == 0) {
            result->insert(x);
        }
    }
}

// Вывод множества по возрастанию или сообщения о пустом множестве
void printSet(const std::set<int>* s) {
    if (s->empty()) {
        std::cout << "Пустое множество\n";
        return;
    }
    bool first = true;
    for (int x : *s) {
        if (!first) {
            std::cout << ' ';
        }
        std::cout << x;
        first = false;
    }
    std::cout << '\n';
}

int main() {
#ifdef _WIN32
    SetConsoleOutputCP(CP_UTF8);   // русский текст в консоли Windows
#endif
    std::set<int> a;
    std::set<int> b;
    std::set<int> result;

    std::cout << "Множество A (количество и элементы): ";
    if (!readSet(&a)) {
        std::cout << "Ошибка ввода\n";
        return 1;
    }
    std::cout << "Множество B (количество и элементы): ";
    if (!readSet(&b)) {
        std::cout << "Ошибка ввода\n";
        return 1;
    }

    onlyInBNegative(&a, &b, &result);
    std::cout << "Результат: ";
    printSet(&result);
    return 0;
}
