#include <iostream>
#include "Fraction.h"

int main() {
    try {
        Fraction a(2, 3);
        Fraction b(3, 4);
        Fraction c;

        
        Fraction f(6, -8);
        std::cout << "Canonical: " << f << '\n';

        std::cout << "a + b = " << a + b << '\n';
        std::cout << "a - b = " << a - b << '\n';
        std::cout << "a * b = " << a * b << '\n';
        std::cout << "a / b = " << a / b << '\n';

        
        std::cout << std::boolalpha;
        std::cout << "a == b: " << (a == b) << '\n';
        std::cout << "a != b: " << (a != b) << '\n';
        std::cout << "a < b: " << (a < b) << '\n';
        std::cout << "a > b: " << (a > b) << '\n';
        std::cout << "a <= b: " << (a <= b) << '\n';
        std::cout << "a >= b: " << (a >= b) << '\n';

        
        std::cout << "++a = " << ++a << '\n';

      
        std::cout << "a++ = " << a++ << '\n';
        std::cout << "New a = " << a << '\n';

       
        std::cout << "--a = " << --a << '\n';

        
        std::cout << "a-- = " << a-- << '\n';
        std::cout << "New a = " << a << '\n';

        
        std::cout << "-a = " << -a << '\n';

        
        std::cout << "!a = " << !a << '\n';

        
        c = a;
        std::cout << "c = a: " << c << '\n';

       
        c += b;
        std::cout << "c += b: " << c << '\n';

        c -= b;
        std::cout << "c -= b: " << c << '\n';

        c *= b;
        std::cout << "c *= b: " << c << '\n';

        c /= b;
        std::cout << "c /= b: " << c << '\n';

        
        double x = a;
        std::cout << "Double: " << x << '\n';

        
        std::cout << "Enter fraction (n/d): ";
        std::cin >> c;

        std::cout << "Fraction: " << c << '\n';

        
        Fraction zero(1, 0);
    }
    catch (const FractionError& e) {
        std::cout << "Error: " << e.message << '\n';
    }

    return 0;
}