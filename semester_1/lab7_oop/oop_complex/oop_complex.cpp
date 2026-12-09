#include "oop_complex.h"

Complex& Complex::operator+=(const Complex& other) {
    real_ += other.real_;
    imag_ += other.imag_;
    return *this;
}

Complex& Complex::operator-=(const Complex& other) {
    real_ -= other.real_;
    imag_ -= other.imag_;
    return *this;
}

Complex& Complex::operator*=(const Complex& other) {
    double r = real_ * other.real_ - imag_ * other.imag_;
    double i = real_ * other.imag_ + imag_ * other.real_;
    real_ = r;
    imag_ = i;
    return *this;
}

Complex& Complex::operator/=(const Complex& other) {
    double d = other.real_ * other.real_ + other.imag_ * other.imag_;
    double r = (real_ * other.real_ + imag_ * other.imag_) / d;
    double i = (imag_ * other.real_ - real_ * other.imag_) / d;
    real_ = r;
    imag_ = i;
    return *this;
}

bool operator==(const Complex& lhs, const Complex& rhs) {
    return lhs.Real() == rhs.Real() && lhs.Imag() == rhs.Imag();
}

bool operator!=(const Complex& lhs, const Complex& rhs) {
    return lhs.Real() != rhs.Real() || lhs.Imag() != rhs.Imag();
}

Complex operator+(const Complex& lhs, const Complex& rhs) {
    return Complex(lhs.Real() + rhs.Real(), lhs.Imag() + rhs.Imag());
}

Complex operator-(const Complex& lhs, const Complex& rhs) {
    return Complex(lhs.Real() - rhs.Real(), lhs.Imag() - rhs.Imag());
}

Complex operator*(const Complex& lhs, const Complex& rhs) {
    return Complex(
        lhs.Real() * rhs.Real() - lhs.Imag() * rhs.Imag(),
        lhs.Real() * rhs.Imag() + lhs.Imag() * rhs.Real()
    );
}

Complex operator/(const Complex& lhs, const Complex& rhs) {
    double d = rhs.Real() * rhs.Real() + rhs.Imag() * rhs.Imag();
    return Complex(
        (lhs.Real() * rhs.Real() + lhs.Imag() * rhs.Imag()) / d,
        (lhs.Imag() * rhs.Real() - lhs.Real() * rhs.Imag()) / d
    );
}

std::ostream& operator<<(std::ostream& os, const Complex& z) {
    os << z.Real() << " " << z.Imag();
    return os;
}

std::istream& operator>>(std::istream& is, Complex& z) {
    double r, i;
    is >> r >> i;
    z.Real(r);
    z.Imag(i);
    return is;
}
