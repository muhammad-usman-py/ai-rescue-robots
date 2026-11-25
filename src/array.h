#pragma once
#include <stdexcept>

using namespace std;

template<class T>
class Array {
    T* data_=nullptr;
    int size_=0;

public:
    Array()=default;

    explicit Array(int count) {
        reset(count);
    }

    ~Array() {
        delete[] data_;
    }

    Array(const Array&)=delete;
    Array& operator=(const Array&)=delete;

    void reset(int count) {
        if(count<0)
            throw invalid_argument("Negative array size");

        T* fresh=count?new T[count]{}:nullptr;
        delete[] data_;
        data_=fresh;
        size_=count;
    }

    void swap(Array& other) noexcept {
        T* p=data_;
        data_=other.data_;
        other.data_=p;

        int n=size_;
        size_=other.size_;
        other.size_=n;
    }

    int size() const {
        return size_;
    }

    T* data() {
        return data_;
    }

    const T* data() const {
        return data_;
    }

    T& operator[](int i) {
        return data_[i];
    }

    const T& operator[](int i) const {
        return data_[i];
    }
};