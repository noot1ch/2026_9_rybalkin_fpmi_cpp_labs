#include "vector_impl.h"

#include <stdexcept>

Vector::Vector() {
    data_ = nullptr;
    size_ = 0;
    capacity_ = 0;
}

Vector::Vector(size_t size) {
    size_ = size;
    capacity_ = size;
    if (size_ > 0) {
        data_ = new int[size_];
        for (size_t i = 0; i < size_; i++) {
            data_[i] = 0;
        }
    } else {
        data_ = nullptr;
    }
}

Vector::Vector(std::initializer_list<int> list) {
    size_ = list.size();
    capacity_ = list.size();
    if (size_ > 0) {
        data_ = new int[capacity_];
        size_t i = 0;
        for (int x : list) {
            data_[i] = x;
            i++;
        }
    } else {
        data_ = nullptr;
    }
}

Vector::Vector(const Vector& other) {
    size_ = other.size_;
    capacity_ = other.capacity_;
    if (capacity_ > 0) {
        data_ = new int[capacity_];
        for (size_t i = 0; i < size_; i++) {
            data_[i] = other.data_[i];
        }
    } else {
        data_ = nullptr;
    }
}

Vector::~Vector() {
    delete[] data_;
}

Vector& Vector::operator=(const Vector& other) {
    if (this == &other) {
        return *this;
    }
    int* new_data = nullptr;
    if (other.capacity_ > 0) {
        new_data = new int[other.capacity_];
        for (size_t i = 0; i < other.size_; i++) {
            new_data[i] = other.data_[i];
        }
    }
    delete[] data_;
    data_ = new_data;
    size_ = other.size_;
    capacity_ = other.capacity_;
    return *this;
}

void Vector::Swap(Vector& other) {
    int* tmp_data = data_;
    data_ = other.data_;
    other.data_ = tmp_data;

    size_t tmp_size = size_;
    size_ = other.size_;
    other.size_ = tmp_size;

    size_t tmp_cap = capacity_;
    capacity_ = other.capacity_;
    other.capacity_ = tmp_cap;
}

int& Vector::At(size_t index) {
    if (index >= size_) {
        throw std::out_of_range("Index out of range");
    }
    return data_[index];
}

const int& Vector::At(size_t index) const {
    if (index >= size_) {
        throw std::out_of_range("Index out of range");
    }
    return data_[index];
}

void Vector::PushBack(int value) {
    if (size_ == capacity_) {
        size_t new_cap = (capacity_ == 0) ? 1 : capacity_ * 2;
        Reserve(new_cap);
    }
    data_[size_] = value;
    size_++;
}

void Vector::PopBack() {
    if (size_ > 0) {
        size_--;
    }
}

void Vector::Clear() {
    size_ = 0;
}

void Vector::Reserve(size_t new_capacity) {
    if (new_capacity <= capacity_) {
        return;
    }
    int* new_data = new int[new_capacity];
    for (size_t i = 0; i < size_; i++) {
        new_data[i] = data_[i];
    }
    delete[] data_;
    data_ = new_data;
    capacity_ = new_capacity;
}

std::ostream& operator<<(std::ostream& os, const Vector& v) {
    os << "[";
    for (size_t i = 0; i < v.Size(); i++) {
        if (i > 0) {
            os << ", ";
        }
        os << v[i];
    }
    os << "]";
    return os;
}
