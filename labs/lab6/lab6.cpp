/* Задание 1.
Разработать шаблон функции для обработки массивов с элементами простого арифметического типа и массивов, элементы которых – строки типа char*. Продемонстрировать использование этого шаблона для конкретных динамических массивов типа int, double, char*. 
Для получения входных данных иметь три варианта:
непосредственный ввод и запись в текстовый файл;
генерирование с помощью датчика случайных чисел и запись в текстовый файл;
ввод из текстового файла, а вывод - в консоль.

Варианты заданий:
Разработать шаблон функции для сортировки одномерного массива с помощью алгоритма “сортировка вставками”.
*/




#include <iostream>
#include <fstream>
#include <cstring>
#include <cstdlib>
#include <ctime>
#include <iomanip>

template <typename T>
bool isLess(const T& a, const T& b){
    return a < b;
}
template <>
bool isLess<char*>(char* const& a, char* const& b){
    return strcmp(a,b) < 0;
}


template <typename T>
void insertionSort(T* arr, int size){
    for (size_t i = 0; i < size; ++i) {
        T key = arr[i];
        int j = i - 1;
        while (j >= 0 && isLess(key, arr[j])){
            arr[j + 1] = arr[j];
            --j;
        }
        arr[j + 1] = key;
    }

}

template <typename T>
T readItem(std::istream& in){
    T x;
    in >> x;
    return x;
}

template <>
char* readItem<char*>(std::istream& in){
    char temp[256];
    in >> std::setw(256) >> temp;
    char* p = new char[strlen(temp) + 1];
    strcpy(p, temp);
    return p;
}
template <typename T>
T randomItem(){
    return static_cast<T>(rand() % 100 - 50);
}
template <>
double randomItem<double>(){
    return (rand() % 10001 - 5000) / 100.0;
}

template <>
char* randomItem<char*>(){
    int len = rand() % 8 + 1;
    char* p = new char[len + 1];
    for (size_t i = 0; i < len; ++i){
        p[i] = 'a' + rand() % 26;
    }
    p[len] = '\0';
    return p;
}

template <typename T>
void printArray(T* arr, int n, std::ostream& out) {
    for (int i = 0; i < n; ++i) out << arr[i] << (i + 1 < n ? ' ' : '\n');
}

template <typename T>
void freeArray(T* arr, int) { delete[] arr; }

template <>
void freeArray<char*>(char** arr, int n) {
    for (int i = 0; i < n; ++i) {
        delete[] arr[i];
    };
    delete[] arr;
}

template <typename T>
void run(int mode, const char* filename) {
    T* arr = nullptr;
    int size = 0;

    if (mode == 1 || mode == 2) {
        std::cout << "Input array size: ";
        std::cin >> size;
        arr = new T[size];
        if (mode == 1) {
            std::cout << "Input elements:\n";
            for (int i = 0; i < size; ++i){
                arr[i] = readItem<T>(std::cin);
            };
        } else {
            for (int i = 0; i < size; ++i) {
                arr[i] = randomItem<T>();
            };
        }
        std::ofstream fout(filename);
        printArray(arr, size, fout);
        std::cout << "Array is written in file " << filename << '\n';
        }
        else {
            std::ifstream fin(filename);
            if (!fin) {
                std::cout << "Unnable to open file " << filename << '\n'; 
                return;
            }
            fin >> size;
            arr = new T[size];
            for (int i = 0; i < size; ++i){
                arr[i] = readItem<T>(fin);
            } 

        }
    std::cout << "Source array:\n";
    printArray(arr, size, std::cout);
    insertionSort(arr, size);
    std::cout << "After sort:\n";
    printArray(arr, size, std::cout);

    freeArray(arr, size);
    }

    int main() {
        srand(static_cast<unsigned int>(time(nullptr)));

        std::cout << "Data type: (1 - int, 2 - double, 3 - char*): ";
        int type; std::cin >> type;
        std::cout << "Mode (1 - manual input + write in file,\n"
            "       2 - random gen + write in file,\n"
            "       3 - read from file + write in console ): ";
        int mode; std::cin >> mode;

        const char* filename = "data.txt";
        switch (type)
        {
        case 1:
            run<int>(mode, filename); break;
        case 2:
            run<double>(mode, filename); break;
        case 3:
            run<char*>(mode, filename); break;
        
        default:
            std::cout << "Incorrect type \n";
        }
        return 0;
    }


