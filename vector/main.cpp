#include <iostream>
#include <algorithm>
#include <utility>
#include <sstream>
#include <string>
#include <cstring>

template <typename T>
class Vector
{
public:
    Vector()
        : size_(0),
          capacity_(0),
          buffer_(nullptr)
    {
    }

    ~Vector()
    {
        delete[] buffer_;
    }

    Vector(const Vector &other) 
        : size_(other.size()),
          capacity_(other.capacity_),
          buffer_(nullptr)
    {
        if (capacity_ > 0) {
            buffer_ = new T[capacity_];
            for (size_t i = 0; i < size_; ++i) {
                buffer_[i] = other.buffer_[i];
            }
        }

    }

    Vector &operator=(const Vector &other) {
        if (this != &other) {
            delete[] buffer_;
            Vector tmp(other);
            std::swap(size_, tmp.size_);
            std::swap(capacity_, tmp.capacity_);
            std::swap(buffer_, tmp.buffer_);
        }
        return *this;
    }

    T &operator[](size_t index)
    {
        return buffer_[index];
    }
    const T &operator[](size_t index) const
    {
        return buffer_[index];
    }

    void push_back(const T &item)
    {
        ensure_capacity(size_ + 1);
        buffer_[size_++] = item;
    }

    void pop_back()
    {
        --size_;
    }

    size_t size() const
    {
        return size_;
    }

    bool empty() const
    {
        return size_ == 0;
    }

private:
    void ensure_capacity(size_t new_size)
    {
        if (new_size <= capacity_)
            return;

        size_t new_capacity = std::max(capacity_, 1ul);
        while (new_capacity < new_size)
        {
            new_capacity *= 2;
        }
        T *new_buffer = new T[new_capacity];
        for (size_t i = 0; i < size_; ++i)
        {
            new_buffer[i] = buffer_[i];
        }
        delete[] buffer_;
        buffer_ = new_buffer;
        capacity_ = new_capacity;
    }

    size_t size_;
    size_t capacity_;
    T *buffer_;
};

template <typename T>
std::ostream &operator<<(std::ostream &os, const Vector<T> &vec)
{
    for (size_t i = 0; i < vec.size(); ++i)
    {
        os << vec[i] << ",";
    }
    return os;
}

struct Blob
{
    double a;
    std::string b;
    int c;
};

std::ostream &operator<<(std::ostream &os, const Blob &blob)
{
    os << "{" << blob.a << ", " << blob.b << ", " << blob.c << "}";
    return os;
}

int main()
{
    {
        Vector<int> vec0;
        vec0.push_back(3);
        vec0.push_back(4);
        vec0.push_back(5);
        std::cout << vec0 << std::endl;
    }
    {
        Vector<Blob> vec;
        vec.push_back({2.0, "hey", 1});
        vec.push_back({3.2, "you", 2});
        const auto v2 = vec;
        std::cout << v2 << std::endl;
    }

    return 0;
}