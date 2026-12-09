#pragma once

#include <cmath>
#include <iostream>

class Complex {
public:
    Complex(double real = 0, double imag = 0) {
        real_ = real;
        imag_ = imag;
    }

    Complex(const Complex& other) {
        real_ = other.real_;
        imag_ = other.imag_;
    }

    Complex& operator=(const Complex& other) {
        real_ = other.real_;
        imag_ = other.imag_;
        return *this;
    }

    double Real() const { return real_; }
    double Imag() const { return imag_; }
    void Real(double real) { real_ = real; }
    void Imag(double imag) { imag_ = imag; }
    double Abs() const { return std::sqrt(real_ * real_ + imag_ * imag_); }

    Complex operator+() const { return *this; }
    Complex operator-() const { return Complex(-real_, -imag_); }

    Complex& operator+=(const Complex& other);
    Complex& operator-=(const Complex& other);
    Complex& operator*=(const Complex& other);
    Complex& operator/=(const Complex& other);

private:
    double real_;
    double imag_;
};

bool operator==(const Complex& lhs, const Complex& rhs);
bool operator!=(const Complex& lhs, const Complex& rhs);

Complex operator+(const Complex& lhs, const Complex& rhs);
Complex operator-(const Complex& lhs, const Complex& rhs);
Complex operator*(const Complex& lhs, const Complex& rhs);
Complex operator/(const Complex& lhs, const Complex& rhs);

std::ostream& operator<<(std::ostream& os, const Complex& z);
std::istream& operator>>(std::istream& is, Complex& z);
