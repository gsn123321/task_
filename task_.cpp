#include <iostream>
#include <numeric>

class Fraction {
private:
    int num;
    int den;

    void simplify() {
        if (den < 0) {
            num = -num;
            den = -den;
        }

        int common = std::gcd(num, den);
        num /= common;
        den /= common;
    }

public:
    Fraction(int numerator, int denominator) : num(numerator), den(denominator) {
        if (den == 0) {
            den = 1;
        }
        simplify();
    }

    Fraction operator-(const Fraction& other) const {
        int newNum = num * other.den - other.num * den;
        int newDen = den * other.den;

        return Fraction(newNum, newDen);
    }

    Fraction operator-(int other) const {
        Fraction r(other, 1);
        return *this - r;
    }

    friend Fraction operator-(int left, const Fraction& other) {
        Fraction l(left, 1);
        return l - other;
    }

    Fraction& operator-=(const Fraction& right) {
        *this = *this - right;
        return *this;
    }

    Fraction& operator--() {
        num -= den;
        simplify();
        return *this;
    }

    Fraction operator--(int) {
        Fraction r(num, den);
        num -= den;
        simplify();
        return r;
    }

    Fraction operator*(const Fraction& other) const {
        int newNum = num * other.num;
        int newDen = den * other.den;

        return Fraction(newNum, newDen);
    }

    Fraction operator*(int other) const {
        Fraction r(other, 1);
        return *this * r;
    }

    friend Fraction operator*(int left, const Fraction& other) {
        Fraction l(left, 1);
        return l * other;
    }

    Fraction& operator*=(const Fraction& right) {
        *this = *this * right;
        return *this;
    }

    Fraction operator/(const Fraction& other) const {
        int newNum = num * other.den;
        int newDen = den * other.num;

        return Fraction(newNum, newDen);
    }

    Fraction operator/(int other) const {
        Fraction r(other, 1);
        return *this / r;
    }

    friend Fraction operator/(int left, const Fraction& other) {
        Fraction l(left, 1);
        return l / other;
    }

    Fraction& operator/=(const Fraction& right) {
        *this = *this / right;
        return *this;
    }

    friend std::ostream& operator<<(std::ostream& os, const Fraction& f) {
        if (f.den == 1) {
            os << f.num;
        }
        else {
            os << f.num << '/' << f.den;
        }
        return os;
    }
};

int main() {
    Fraction f1(3, 5);
    Fraction f2(1, 5);


    std::cout << --f1 << '\n';
    std::cout << f1-- << '\n';
    std::cout << f1 << '\n';


    std::cout << f1 - f2 << '\n';
    std::cout << f1 - 2 << '\n';
    std::cout << 2 - f1 << '\n';

    f1 -= f2;
    std::cout << f1 << '\n';


    std::cout << f1 * f2 << '\n';
    std::cout << f1 * 2 << '\n';
    std::cout << 2 * f1 << '\n';

    f1 *= f2;
    std::cout << f1 << '\n';


    std::cout << f1 / f2 << '\n';
    std::cout << f1 / 2 << '\n';
    std::cout << 2 / f1 << '\n';

    f1 /= f2;
    std::cout << f1 << '\n';

}
