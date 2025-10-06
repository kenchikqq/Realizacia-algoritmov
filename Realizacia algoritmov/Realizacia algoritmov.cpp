#include <iostream>
#include <vector>
#include <random>
#include <chrono>
#include <iomanip>

using namespace std;

// счетчики
int comparisons = 0;
int swaps = 0;

// сброс счетчиков
void resetCounters() {
    comparisons = 0;
    swaps = 0;
}

// генерация случайного массива
vector<int> generateArray(int size) {
    vector<int> arr(size);
    random_device rd;
    mt19937 gen(rd());
    uniform_int_distribution<> dis(1, 1000);

    for (int i = 0; i < size; i++) {
        arr[i] = dis(gen);
    }
    return arr;
}

// пузырьком
void bubbleSort(vector<int>& arr) {
    int n = arr.size();
    for (int i = 0; i < n - 1; i++) {
        for (int j = 0; j < n - i - 1; j++) {
            comparisons++;
            if (arr[j] > arr[j + 1]) {
                swap(arr[j], arr[j + 1]);
                swaps++;
            }
        }
    }
}

// вставками
void insertionSort(vector<int>& arr) {
    int n = arr.size();
    for (int i = 1; i < n; i++) {
        int key = arr[i];
        int j = i - 1;

        while (j >= 0) {
            comparisons++;
            if (arr[j] > key) {
                arr[j + 1] = arr[j];
                swaps++;
                j--;
            }
            else {
                break;
            }
        }
        arr[j + 1] = key;
    }
}

// выбором
void selectionSort(vector<int>& arr) {
    int n = arr.size();
    for (int i = 0; i < n - 1; i++) {
        int min_idx = i;
        for (int j = i + 1; j < n; j++) {
            comparisons++;
            if (arr[j] < arr[min_idx]) {
                min_idx = j;
            }
        }
        if (min_idx != i) {
            swap(arr[i], arr[min_idx]);
            swaps++;
        }
    }
}

// копируем массив
vector<int> copyArray(const vector<int>& original) {
    return vector<int>(original);
}

int main() {
    setlocale(LC_ALL, "Russian");

    cout << "алгоритмы сортивровки" << endl;
    cout << "====================" << endl;
    cout << "Размер | Алгоритм    | Сравнения | Перестановки" << endl;
    cout << "-------|-------------|-----------|-------------" << endl;

    vector<int> sizes = { 10, 100, 1000 };

    for (int size : sizes) {
        // генерируем тестовый массив
        vector<int> originalArray = generateArray(size);

        // пузырьком

        vector<int> arr1 = copyArray(originalArray);
        resetCounters();
        auto start1 = chrono::high_resolution_clock::now();
        bubbleSort(arr1);
        auto end1 = chrono::high_resolution_clock::now();
        double time1 = chrono::duration<double, milli>(end1 - start1).count();

        cout << setw(6) << size << " | Пузырьком   | "
            << setw(9) << comparisons << " | "
            << setw(11) << swaps << " | "
            << fixed << setprecision(3) << time1 << " мс" << endl;

        // вставками

        vector<int> arr2 = copyArray(originalArray);
        resetCounters();
        auto start2 = chrono::high_resolution_clock::now();
        insertionSort(arr2);
        auto end2 = chrono::high_resolution_clock::now();
        double time2 = chrono::duration<double, milli>(end2 - start2).count();

        cout << setw(6) << size << " | Вставками   | "
            << setw(9) << comparisons << " | "
            << setw(11) << swaps << " | "
            << fixed << setprecision(3) << time2 << " мс" << endl;

        // выбором

        vector<int> arr3 = copyArray(originalArray);
        resetCounters();
        auto start3 = chrono::high_resolution_clock::now();
        selectionSort(arr3);
        auto end3 = chrono::high_resolution_clock::now();
        double time3 = chrono::duration<double, milli>(end3 - start3).count();

        cout << setw(6) << size << " | Выбором     | "
            << setw(9) << comparisons << " | "
            << setw(11) << swaps << " | "
            << fixed << setprecision(3) << time3 << " мс" << endl;

        cout << "-------|-------------|-----------|-------------" << endl;
    }

   

    return 0;
}