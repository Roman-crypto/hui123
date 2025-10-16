// Лабораторна робота 1 Скальський К22-1.cpp : Этот файл содержит функцию "main". Здесь начинается и заканчивается выполнение программы.
//

#include <iostream>
#include <vector>
#include <chrono>

using namespace std;
using namespace std::chrono;

// Функція для виведення масиву
void printArray(const vector<int>& arr) {
    for (int val : arr)
        cout << val << " ";
    cout << endl;
}

// 1. Бульбашкове сортування
void bubbleSort(vector<int>& arr) {
    int n = arr.size();
    for (int i = n - 1; i > 0; i--) {
        for (int j = 0; j < i; j++) {
            if (arr[j] > arr[j + 1]) {
                swap(arr[j], arr[j + 1]);
            }
        }
    }
}

// 2. Шейкер-сортування
void shakerSort(vector<int>& arr) {
    int n = arr.size();
    bool exchange;
    do {
        exchange = false;
        for (int i = n - 1; i > 0; --i) {
            if (arr[i - 1] > arr[i]) {
                swap(arr[i - 1], arr[i]);
                exchange = true;
            }
        }
        for (int i = 1; i < n; ++i) {
            if (arr[i - 1] > arr[i]) {
                swap(arr[i - 1], arr[i]);
                exchange = true;
            }
        }
    } while (exchange);
}

// 3. Сортування методом вибору
void selectionSort(vector<int>& arr) {
    int n = arr.size();
    for (int i = 0; i < n - 1; i++) {
        int minIndex = i;
        for (int j = i + 1; j < n; j++) {
            if (arr[j] < arr[minIndex]) {
                minIndex = j;
            }
        }
        swap(arr[i], arr[minIndex]);
    }
}

// 4. Сортування методом включення
void insertionSort(vector<int>& arr) {
    int n = arr.size();
    for (int i = 1; i < n; i++) {
        int key = arr[i];
        int j = i - 1;
        while (j >= 0 && arr[j] > key) {
            arr[j + 1] = arr[j];
            j--;
        }
        arr[j + 1] = key;
    }
}

// 5. Сортування підрахунком
void countingSort(const vector<int>& in, vector<int>& out) {
    int n = in.size();
    vector<int> count(n, 0);
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            if (in[j] < in[i]) count[i]++;
        }
        out[count[i]] = in[i];
    }
}

// 6. Швидке сортування
void quickSort(vector<int>& arr, int left, int right) {
    int i = left, j = right;
    int pivot = arr[(left + right) / 2];
    while (i <= j) {
        while (arr[i] < pivot) i++;
        while (arr[j] > pivot) j--;
        if (i <= j) {
            swap(arr[i], arr[j]);
            i++;
            j--;
        }
    }
    if (left < j) quickSort(arr, left, j);
    if (i < right) quickSort(arr, i, right);
}

// 7. Сортування злиттям
void merge(vector<int>& arr, vector<int>& temp, int left, int mid, int right) {
    int i = left, j = mid, k = left;
    while (i < mid && j < right) {
        if (arr[i] <= arr[j]) temp[k++] = arr[i++];
        else temp[k++] = arr[j++];
    }
    while (i < mid) temp[k++] = arr[i++];
    while (j < right) temp[k++] = arr[j++];
    for (i = left; i < right; i++) arr[i] = temp[i];
}

void mergeSort(vector<int>& arr, vector<int>& temp, int left, int right) {
    if (right - left <= 1) return;
    int mid = (left + right) / 2;
    mergeSort(arr, temp, left, mid);
    mergeSort(arr, temp, mid, right);
    merge(arr, temp, left, mid, right);
}

// Функція для заміру часу сортування та виведення результатів
void testSortFunction(void (*sortFunc)(vector<int>&), vector<int> arr, const string& sortName) {
    auto start = high_resolution_clock::now();
    sortFunc(arr);
    auto stop = high_resolution_clock::now();
    auto duration = duration_cast<microseconds>(stop - start);
    cout << sortName << ": ";
    printArray(arr);
    cout << "Час виконання: " << duration.count() << " мікросекунд\n\n";
}

// Функція для тестування алгоритмів сортування з заміром часу
void testSortingAlgorithms(vector<int> arr) {
    cout << "Початковий масив: ";
    printArray(arr);

    // Копії масиву для кожного алгоритму
    vector<int> temp(arr.size());
    vector<int> arrForCountingSort(arr.size());

    // Виклик для кожного алгоритму
    testSortFunction(bubbleSort, arr, "Бульбашкове сортування");
    testSortFunction(shakerSort, arr, "Шейкерне сортування");
    testSortFunction(selectionSort, arr, "Сортування методом вибору");
    testSortFunction(insertionSort, arr, "Сортування вставками");

    // Сортування підрахунком (відмінний спосіб виклику)
    auto start = high_resolution_clock::now();
    countingSort(arr, arrForCountingSort);
    auto stop = high_resolution_clock::now();
    auto duration = duration_cast<microseconds>(stop - start);
    cout << "Сортування підрахунком: ";
    printArray(arrForCountingSort);
    cout << "Час виконання: " << duration.count() << " мікросекунд\n\n";

    // Швидке сортування
    vector<int> quickArr = arr;
    start = high_resolution_clock::now();
    quickSort(quickArr, 0, quickArr.size() - 1);
    stop = high_resolution_clock::now();
    duration = duration_cast<microseconds>(stop - start);
    cout << "Швидке сортування: ";
    printArray(quickArr);
    cout << "Час виконання: " << duration.count() << " мікросекунд\n\n";

    // Сортування злиттям
    vector<int> mergeArr = arr;
    start = high_resolution_clock::now();
    mergeSort(mergeArr, temp, 0, mergeArr.size());
    stop = high_resolution_clock::now();
    duration = duration_cast<microseconds>(stop - start);
    cout << "Сортування злиттям: ";
    printArray(mergeArr);
    cout << "Час виконання: " << duration.count() << " мікросекунд\n\n";
}

int main() {
    vector<int> arr = { 34, 7, 23, 32, 5, 62 };
    testSortingAlgorithms(arr);
    return 0;
}






