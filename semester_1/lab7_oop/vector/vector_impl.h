#pragma once

#include <cstddef>
#include <initializer_list>
#include <iostream>

class Vector {
public:
    Vector();
    Vector(size_t size);
    Vector(std::initializer_list<int> list);
    Vector(const Vector& other);
    ~Vector();

    Vector& operator=(const Vector& other);

    void Swap(Vector& other);

    int& operator[](size_t index) { return data_[index]; }
    const int& operator[](size_t index) const { return data_[index]; }

    int& At(size_t index);
    const int& At(size_t index) const;

    size_t Size() const { return size_; }
    size_t Capacity() const { return capacity_; }

    void PushBack(int value);
    void PopBack();
    void Clear();
    void Reserve(size_t new_capacity);

private:
    int* data_;
    size_t size_;
    size_t capacity_;
};

std::ostream& operator<<(std::ostream& os, const Vector& v);
