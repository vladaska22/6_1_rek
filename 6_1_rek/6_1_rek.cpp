#include <iostream>
#include <iomanip> // Для setw
#include <cstdlib> // Для rand() і srand()
#include <ctime>   // Для time()

using namespace std;

// --- Допоміжні функції (вони не рекурсивні) ---

/**
 * @brief Генерує випадкове число у заданому діапазоні [min, max].
 */
int getRandom(int min, int max) {
    return min + rand() % (max - min + 1);
}

/**
 * @brief Перевіряє, чи задовольняє елемент критерію.
 * Критерій: додатний або нуль ТА парний.
 */
bool meetsCriterion(int x) {
    return (x >= 0) && (x % 2 == 0);
}

// --- Функції для роботи з масивом (Рекурсивні) ---

/**
 * @brief Заповнює 'n' елементів масиву випадковими числами (рекурсивно).
 */
void fillArrayRecursive(int arr[], int n, int min, int max) {
    if (n <= 0) { // Базовий випадок
        return;
    }
    // Заповнюємо поточний елемент (n-1)
    arr[n - 1] = getRandom(min, max);
    // Рекурсивний виклик для решти (n-1) елементів
    fillArrayRecursive(arr, n - 1, min, max);
}

/**
 * @brief Виводить масив на екран, починаючи з індексу 'i' (рекурсивно).
 */
void printArrayRecursive(const int arr[], int size, int i) {
    if (i == size) { // Базовий випадок (дійшли до кінця)
        cout << endl;
        return;
    }
    // Друкуємо поточний елемент
    cout << setw(4) << arr[i];
    // Рекурсивний виклик для наступного елемента (i+1)
    printArrayRecursive(arr, size, i + 1);
}

/**
 * @brief Рахує кількість елементів у 'n' елементах (рекурсивно).
 */
int countElementsRecursive(const int arr[], int n) {
    if (n <= 0) { // Базовий випадок
        return 0;
    }
    // Перевіряємо поточний елемент (n-1)
    int count = meetsCriterion(arr[n - 1]) ? 1 : 0;
    // Додаємо до нього результат підрахунку для решти (n-1) елементів
    return count + countElementsRecursive(arr, n - 1);
}

/**
 * @brief Обчислює суму елементів у 'n' елементах (рекурсивно).
 */
int sumElementsRecursive(const int arr[], int n) {
    if (n <= 0) { // Базовий випадок
        return 0;
    }
    // Беремо значення поточного елемента (n-1), якщо він підходить
    int sum = meetsCriterion(arr[n - 1]) ? arr[n - 1] : 0;
    // Додаємо до нього суму решти (n-1) елементів
    return sum + sumElementsRecursive(arr, n - 1);
}

/**
 * @brief Замінює нулями елементи у 'n' елементах (рекурсивно).
 */
void replaceElementsRecursive(int arr[], int n) {
    if (n <= 0) { // Базовий випадок
        return;
    }
    // Обробляємо поточний елемент (n-1)
    if (meetsCriterion(arr[n - 1])) {
        arr[n - 1] = 0;
    }
    // Рекурсивний виклик для решти (n-1) елементів
    replaceElementsRecursive(arr, n - 1);
}

// --- Головна функція ---

int main() {
    // Встановлення української локалі
    setlocale(LC_ALL, "Ukrainian");

    // Ініціалізація генератора (з виправленням C4244)
    srand(static_cast<unsigned int>(time(NULL)));

    // Параметри завдання
    const int SIZE = 25;
    const int MIN_VAL = -4; // Діапазон (-5, ..., 12) -> [-4, 11]
    const int MAX_VAL = 11;

    int t[SIZE];

    cout << "--- Спосіб 2: Рекурсивний ---" << endl;

    // 1. Сформувати масив
    fillArrayRecursive(t, SIZE, MIN_VAL, MAX_VAL);

    // 2. Вивести його на екран
    cout << "Початковий масив:" << endl;
    printArrayRecursive(t, SIZE, 0); // Починаємо друк з індексу 0

    // 3. Виконати обчислення
    int count = countElementsRecursive(t, SIZE);
    int sum = sumElementsRecursive(t, SIZE);

    // 4. Вивести результат
    cout << "\nКількість елементів (>= 0 та парні): " << count << endl;
    cout << "Сума цих елементів: " << sum << endl;

    // 5. Замінити елементи
    replaceElementsRecursive(t, SIZE);

    // 6. Вивести модифікований масив
    cout << "\nМодифікований масив:" << endl;
    printArrayRecursive(t, SIZE, 0);

    return 0;
}