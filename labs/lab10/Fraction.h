#ifndef FRACTION_H
#define FRACTION_H
#include <iostream>

class FractionError {
    public:
    const char* message;
    
    FractionError(const char* msg) {
        message = msg;
    }
};

class Fraction {
    private:
    int p;
    int q;

    int gcd(int a, int b) const;
    void reduce();
    public:
    Fraction(int p = 0, int q = 1);

   
    Fraction operator+(const Fraction& f) const;
    Fraction operator-(const Fraction& f) const;
    Fraction operator*(const Fraction& f) const;
    Fraction operator/(const Fraction& f) const;

    
    bool operator==(const Fraction& f) const;
    bool operator!=(const Fraction& f) const;
    bool operator<(const Fraction& f) const;
    bool operator>(const Fraction& f) const;
    bool operator<=(const Fraction& f) const;
    bool operator>=(const Fraction& f) const;

    
    Fraction& operator++();
    Fraction operator++(int);
    Fraction& operator--();
    Fraction operator--(int);

    
    Fraction operator-() const;
    Fraction operator!() const;

   
    Fraction& operator=(const Fraction& f);

    
    Fraction& operator+=(const Fraction& f);
    Fraction& operator-=(const Fraction& f);
    Fraction& operator*=(const Fraction& f);
    Fraction& operator/=(const Fraction& f);

    
    operator double() const;

   
    friend std::istream& operator>>(
        std::istream& in, Fraction& f
    );

    friend std::ostream& operator<<(
        std::ostream& out, const Fraction& f
    );
};


#endif