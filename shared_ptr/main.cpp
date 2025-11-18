#include <iostream>
#include <algorithm>
#include <utility>
#include <sstream>
#include <string>
#include <cstring>
#include <atomic>

namespace sh
{

    template <typename T>
    class SharedPtr
    {
    public:
        SharedPtr()
            : ptr_(nullptr), refCount_(nullptr) {}

        SharedPtr(T *ptr)
            : ptr_(ptr),
              refCount_(new std::atomic<int>{1}) {}

        ~SharedPtr()
        {
            release();
        }

        SharedPtr(const SharedPtr& other) 
        : ptr_(other.ptr_), refCount_(other.refCount_)
        {
            if (refCount_) {
                ++(*refCount_);
            }
        }
        SharedPtr& operator=(const SharedPtr& other) {
            if (this != &other) {
                release();
                SharedPtr tmp(other);
                std::swap(ptr_, tmp.ptr_);
                std::swap(refCount_, tmp.refCount_);
            }
            return *this;
        }

        SharedPtr(SharedPtr&& other) noexcept 
            : ptr_(other.ptr_), refCount_(other.refCount_)
        {
            other.ptr_ = nullptr;
            other.refCount_ = nullptr;
        }

        SharedPtr& operator=(SharedPtr&& other) noexcept {
            if (this != &other) {
                release();
                SharedPtr tmp(std::move(other));
                std::swap(ptr_, tmp.ptr_);
                std::swap(refCount_, tmp.refCount_);
            }
            return *this;
        }

        T& operator*() const {
            return *ptr_;
        }

        T* operator->() const {
            return ptr_;
        }

        T* get() const {
            return ptr_;
        }

        int use_count() const
        {
            return refCount_->load(std::memory_order_relaxed);
        }

    private:
        void release() {
            if (!ptr_) return;
            
            if (--(*refCount_) == 0)
            {
                delete ptr_;
                delete refCount_;
                std::cout << "SharedPtr " << ptr_ << " destroyed" << std::endl;
            }
            ptr_ = nullptr;
            refCount_ = nullptr;
        }

        T *ptr_;
        std::atomic<int> *refCount_;
    };

} // namespace sh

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
    sh::SharedPtr p1(new Blob{2.0, "hey", 3});
    std::cout << "*p1=" << *p1 << ", use_count=" << p1.use_count() << std::endl;

    {
        sh::SharedPtr p2 = p1;
        std::cout << "*p2=" << *p2 << ", p1.use_count=" << p1.use_count() << ", p2.use_count=" << p2.use_count() << std::endl;

        sh::SharedPtr p3 = std::move(p2);
        std::cout << "*p3=" << *p3 << ", p3.use_count=" << p3.use_count() << std::endl;
    }

    return 0;
}