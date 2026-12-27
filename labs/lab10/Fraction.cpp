#include "Fraction.h"


int Fraction::gcd(int a, int b) const {
    a = std::abs(a);
    b = std::abs(b);

    while (b != 0) {
        int r = a % b;
        a = b;
        b = r;
    }

    return a;
}
void Fraction::reduce() {
    if (q == 0) {
        throw FractionError("Division by zero!");
    }
    if (q < 0) {
        p = -p;
        q = -q;
    }

    int g = gcd(p, q);

    p /= g;
    q /= g;

}

Fraction::Fraction(int p, int q) {
    this->p = p;
    this->q = q;

    reduce();
}

Fraction Fraction::operator+(const Fraction& f) const {
    return Fraction(p * f.q + q * f.p, q * f.q);
}
Fraction Fraction::operator-(const Fraction& f) const {
    return Fraction(p * f.q - f.p * q, q * f.q);
}

Fraction Fraction::operator*(const Fraction& f) const {
    return Fraction(p * f.p, q * f.q);
}

Fraction Fraction::operator/(const Fraction& f) const {
    if (f.p == 0) {
        throw FractionError("Division by zero!");
    }

    return Fraction(p * f.q, q * f.p);
}

bool Fraction::operator==(const Fraction& f) const {
    return (p == f.p && q == f.q);
}
bool Fraction::operator!=(const Fraction& f) const {
    return !(*this == f);
}
bool Fraction::operator<(const Fraction& f) const {
    return 1LL * p * f.q < 1LL * q * f.p;
}
bool Fraction::operator>(const Fraction& f) const {
    return f < *this;
}
bool Fraction::operator>=(const Fraction& f) const{
    return !(*this < f);
}
bool Fraction::operator<=(const Fraction& f) const{
    return !(*this > f);
}

Fraction& Fraction::operator++(){
    p += q;
    reduce();

    return *this;   
}

Fraction Fraction::operator++(int){
    Fraction temp = *this;
    ++(*this);
    return temp;
}

Fraction& Fraction::operator--(){
    p -= q;
    reduce();

    return *this;   
}

Fraction Fraction::operator--(int){
    Fraction temp = *this;
    --(*this);
    return temp;
}

Fraction Fraction::operator-() const {
    return Fraction(-p, q);
}

Fraction Fraction::operator!() const {
    if (p == 0){
        throw FractionError("Cannot reverse zero!");
    }
    return Fraction(q,p);
}

Fraction& Fraction::operator=(const Fraction& f) {
    if (this != &f){
        p = f.p;
        q = f.q;
    }
    return *this;
}

Fraction& Fraction::operator+=(const Fraction& f) {
    *this = *this + f;
    return *this;
}
Fraction& Fraction::operator-=(const Fraction& f) {
    *this = *this - f;
    return *this;
}
Fraction& Fraction::operator*=(const Fraction& f) {
    *this = *this * f;
    return *this;
}
Fraction& Fraction::operator/=(const Fraction& f) {
    *this = *this / f;
    return *this;
}
Fraction::operator double() const {
    return static_cast<double>(p) / q;
}

std::istream& operator>>(std::istream& in, Fraction& f){
    int p, q;
    char slash;

    if (in >> p >> slash >> q) {
        if (slash != '/') {
            throw FractionError("Incorrect fraction format!");
        }
        f = Fraction(p, q);
    }
    return in;
}
std::ostream& operator << (std::ostream& out, const Fraction& f){
    out << f.p << '/' << f.q;
    return out;
}