#include <iostream>
#include <cmath>
#include <iomanip>
using Function = double (*)(double);
using Method = double (*)(Function, double, double, int);

double f1(double x)
{
    return sqrt(exp(x) - 1);
}
double f2(double x)
{
    return exp(x) * sin(x);
}
double f3(double x)
{
    return (x * x - 1) * pow(10, -2 * x);
}

double countLeftRect(Function f, double a, double b, int n)
{
    double h = (b - a) / n;
    double sum = 0;

    for (size_t i = 0; i < n; ++i){
        sum += f(a + i * h);
    }
    return h * sum;
}

double countRightRect(Function f, double a, double b, int n) 
{
    double h = (b - a) / n;
    double sum = 0;

    for (size_t i = 1; i <= n; ++i){
        sum += f(a + i * h);
    }
    return h * sum;
}

double countMiddleRect(Function f, double a, double b, int n)
{
    double h = (b - a) / n;
    double sum = 0;

    for (size_t i = 0; i < n; ++i){
        sum += f(a + (i + 0.5) * h);
    }
    return h * sum;
}
double countTrapezoids(Function f, double a, double b, int n)
{
    double h = (b - a) / n;
    double sum = (f(a) + f(b)) / 2;

    for (size_t i = 1; i < n; ++i){
        sum += f(a + i * h);
    }
    return h * sum;
}
double countSimpson(Function f, double a, double b, int n)
{
    double h = (b - a) / n;
    double sum = f(a) + f(b);

    for (size_t i = 1; i < n; ++i){
        if (i % 2 == 0)
        {
            sum +=2 * f(a + i * h);
        }
        else {
            sum += 4 * f(a + i * h);
        }
    }

    return h * sum / 3;
}
double calculate(Method method, Function f, double a, double b, double eps, int& n){
    n = 4;

    double s1 = method(f, a, b, n);

    while (n < 100000000)
    {
        n *= 2;

        double s2 = method(f, a, b, n);

        if (fabs(s1 - s2) < eps)
            return s2;

        s1 = s2;

    } 

    return s1;
}
int main(){
    Function functions[] = { f1, f2, f3 };

    
    Method methods[] = {
        countLeftRect,
        countRightRect,
        countMiddleRect,
        countTrapezoids,
        countSimpson
    };

    const char* methodNames[] = {
        "Left rectangles",
        "Right rectangles",
        "Middle rectangles",
        "Trapezoids",
        "Simpson"
    };

    double a[] = { 0.2, 0, 0 };
    double b[] = { 2.1, 1.5707963267948966, 0.5 };

    double eps;

    int choice;

    std::cout << "Choose integral:\n";
    std::cout << "1. Integral sqrt(e^x - 1), [0.2; 2.1]\n";
    std::cout << "2. Integral e^x * sin(x), [0; pi/2]\n";
    std::cout << "3. Integral (x^2 - 1) * 10^(-2x), [0; 0.5]\n";

    std::cin >> choice;

    if (choice < 1 || choice > 3)
    {
        std::cout << "Invalid integral number!\n";
        return 1;
    }

    std::cout << "Enter precision eps: ";
    std::cin >> eps;

    if (eps <= 0)
    {
        std::cout << "Precision must be greater than zero!\n";
        return 1;
    }

    int index = choice - 1;

    std::cout << std::fixed << std::setprecision(10);

    std::cout << "\nРезультаты вычислений:\n\n";

    for (int i = 0; i < 5; i++)
    {
        int n;

        double result = calculate(
            methods[i],
            functions[index],
            a[index],
            b[index],
            eps,
            n
        );

        std::cout << methodNames[i] << ":\n";
        std::cout << "Значение интеграла = " << result << '\n';
        std::cout << "Число разбиений n = " << n << "\n\n";
    }

    return 0;
}
