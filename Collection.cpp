#include "Collection.h"

void Collection::resize(std::size_t newcap){
    Shape** fresh = newcap ? new Shape*[newcap]:nullptr;
    for(std::size_t i = 0; i < size_; ++i){
        fresh[i] = std::move(data_[i]);
    }
    delete[] data_;
    data_ = fresh;
    capacity_ = newcap;
}

void Collection::needrealloc(std::size_t need){
    if(need <= capacity_) return;
    std::size_t newcap = (capacity_ == 0) ? 1 : capacity_*2;
    while (newcap < need) newcap *= 2;
    resize(newcap);
}

Collection::Collection(): data_(nullptr), size_(0), capacity_(0){}

Collection::Collection(const Collection& other): data_(new Shape*[other.capacity_]), size_(other.size_), capacity_(other.capacity_){
    for(std::size_t i = 0; i < size_; ++i) {
        data_[i] = other.data_[i]->clone();
    }
}

Collection::Collection(Collection&& other): data_(other.data_), size_(other.size_), capacity_(other.capacity_){
    other.data_ = nullptr;
    other.size_ = 0;
    other.capacity_ = 0;
}

void Collection::swap(Collection& other) noexcept{
    std::swap(data_, other.data_);
    std::swap(size_, other.size_);
    std::swap(capacity_, other.capacity_);
}

Collection& Collection::operator=(const Collection& other){
    if(this != &other){
        Collection tmp(other);
        swap(tmp);
    }
    return *this;
}

Collection& Collection::operator=(Collection&& other){
    if(this != &other){
        data_= other.data_;
        size_ = other.size_;
        capacity_ = other.capacity_;
        
        other.data_= nullptr;
        other.size_ = 0;
        other.capacity_ = 0;
    }
    return *this;
}

Collection::~Collection(){
    for (std::size_t i = 0; i < size_; ++i) {
        delete data_[i];
    }
    delete[] data_;
}

Shape* Collection::operator[](const std::size_t idx){
    return data_[idx];
}

void Collection::append(Shape* fig){
    needrealloc(size_+1);
    data_[size_] = fig;
    ++size_;
}

double Collection::metric(){
    double res = 0.0;
    for(std::size_t i = 0; i < size_; ++i){
        res += data_[i]->metric();
    }
    return res;
}

void Collection::pop(const std::size_t idx){
    if(idx >= size_){
        return;
    }
    delete data_[idx];
    for(std::size_t i = idx; i < size_-1; ++i){
        data_[i] = data_[i+1];
    }
    --size_;
    data_[size_] = nullptr;
    return;
}