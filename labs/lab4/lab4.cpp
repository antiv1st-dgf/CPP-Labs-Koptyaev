/*В целочисленной квадратной матрице найти:
- максимальный элемент в тех столбцах, которые не содержат положительных
элементов;
- подсчитать количество отрицательных элементов в нижнем правом
треугольнике квадратной матрицы, включая диагональ.*/



#include <iostream>
#include <vector>
#include <array>
#include <cstdlib>


template <typename T>
void fillMatrix(T& matrix, int32_t size) {
    size_t fillType = 0;
    std::cout << "Choose filling method: (1 - manual, 2 - random)\n";
    std::cin >> fillType;
    switch (fillType)
    {
    case 1:
        std::cout << "Enter " << size << " elements separated by space:\n";
        for (size_t i = 0; i < size; ++i){
            for (size_t j = 0; j < size; ++j){
                std::cin >> matrix[i][j];
            }
            
        }
        std::cout << "Input completed\n";
        break;
    case 2:
        for (size_t i = 0; i < size; ++i){
            for (size_t j = 0; j < size; ++j){
                matrix[i][j] = rand() % 100 - 50;
            }
            
        }
        std::cout << "Your matrix: \n";
        for (size_t i = 0; i < size; ++i){
            for (size_t j = 0; j < size; ++j)
            {
                std::cout << matrix[i][j] << " ";
            }
        }
        std::cout << "\n";
        break;

    default:
        std::cout << "Invalid filling method choice!\n";
        std::exit(1);
    }
}
template <typename T>
int countRightTriangle(T& matrix, int32_t size) {
    int count = 0;
    for (size_t i = 0; i < size; ++i)
    {
        for (size_t j = size - 1 - i; j < size; ++j) {
            if (matrix[i][j] < 0) {
                ++count;
            }

        }
    }
    return count;
}

template <typename T>
int findMaxNegative(T& matrix, int32_t size) {
    int max_element = 0;
    bool found = false;

    for (size_t j = 0; j < size; ++j) {
        bool hasPositive = false;

        for (size_t i = 0; i < size; ++i) {
            if (matrix[i][j] > 0) {
                hasPositive = true;
                break;
            }
        }

        if (!hasPositive) {
            for (size_t i = 0; i < size; ++i) {
                if (matrix[i][j] < 0 &&
                    (!found || matrix[i][j] > max_element)) {

                    max_element = matrix[i][j];
                    found = true;
                }
            }
        }
    }

    return max_element;
}
void processMatrix(){
    int32_t size = 0;
    std::cout << "Input size: \n";

    std::cin >> size;
    if (size <= 0 || size > 100) {
    std::cout << "Invalid size!\n";
    std::exit(1);
    }

    size_t matrixType = 0;
    std::cout << "Select matrix type (1 - C-dynamic, 2 - vector, 3 - array.):\n";
    std::cin >> matrixType;


    switch (matrixType)
    {
    case 1:{
        int32_t** matrix = new int32_t*[size];
        for (size_t i = 0; i < size; ++i){
            matrix[i] = new int32_t[size];
        }
        fillMatrix(matrix, size);
        std::cout << "Max negative number: " << findMaxNegative(matrix, size) << "\n";
        std::cout << "Summary of the bottom right triangle: " << countRightTriangle(matrix, size) << "\n";
        for (size_t i = 0; i < size; ++i) {
            delete[] matrix[i];
        }

        delete[] matrix;
        break;
    }
    case 2: {
        std::vector<std::vector<int>> vecMatrix(size, std::vector<int>(size));

        fillMatrix(vecMatrix, size);
        std::cout << "Max negative number: " << findMaxNegative(vecMatrix, size) << "\n";
        std::cout << "Summary of the bottom right triangle: " << countRightTriangle(vecMatrix, size) << "\n";

        break;}
    case 3:
        {
        std::array<std::array<int, 100>, 100> arrMatrix;
        fillMatrix(arrMatrix, size);
        std::cout << "Max negative number: " << findMaxNegative(arrMatrix, size) << "\n";
        std::cout << "Summary of the bottom right triangle: " << countRightTriangle(arrMatrix, size) << "\n";

        break;}
    default:
        {
        std::cout << "Wrong number.";
        std::exit(1);
        break;
        }
    }
}
int main() {
    

    processMatrix();
    
    return 0;
    
}