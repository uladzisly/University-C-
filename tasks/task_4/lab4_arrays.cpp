#include <iostream>
#ifdef _WIN32
#include <windows.h>
#endif

const int N = 5;   // размер массивов A и B

// Считает элементы arr[0..n-1], меньшие t;
// результат записывается по адресу out
void countLess(const int* arr, int n, int t, int* out) {
    *out = 0;
    for (int i = 0; i < n; ++i) {
        if (arr[i] < t) {
            ++(*out);
        }
    }
}

// Определяет порядок вывода: true - первым A (при равенстве тоже A)
bool chooseFirst(int countA, int countB) {
    return countA >= countB;
}

// Ввод n элементов массива; false, если ввод некорректен
bool readArray(int* arr, int n) {
    for (int i = 0; i < n; ++i) {
        if (!(std::cin >> arr[i])) {
            return false;
        }
    }
    return true;
}

// Вывод массива с подписью
void printArray(const char* name, const int* arr, int n) {
    std::cout << name << ":";
    for (int i = 0; i < n; ++i) {
        std::cout << ' ' << arr[i];
    }
    std::cout << '\n';
}

int main() {
#ifdef _WIN32
    SetConsoleOutputCP(CP_UTF8);   // русский текст в консоли Windows
#endif
    int a[N];
    int b[N];
    int t;

    std::cout << "Введите 5 элементов массива A: ";
    if (!readArray(a, N)) {
        std::cout << "Ошибка ввода\n";
        return 1;
    }
    std::cout << "Введите 5 элементов массива B: ";
    if (!readArray(b, N)) {
        std::cout << "Ошибка ввода\n";
        return 1;
    }
    std::cout << "Введите t: ";
    if (!(std::cin >> t)) {
        std::cout << "Ошибка ввода\n";
        return 1;
    }

    int countA = 0;
    int countB = 0;
    countLess(a, N, t, &countA);
    countLess(b, N, t, &countB);
    std::cout << "Элементов, меньших t: A = " << countA
              << ", B = " << countB << '\n';

    bool firstIsA = chooseFirst(countA, countB);
    const int* first = firstIsA ? a : b;
    const int* second = firstIsA ? b : a;
    printArray(firstIsA ? "A" : "B", first, N);
    printArray(firstIsA ? "B" : "A", second, N);
    return 0;
}
