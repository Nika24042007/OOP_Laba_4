#pragma once
#include "Shape.h"

class Collection{
    private:
        Shape** data_;
        std::size_t size_;
        std::size_t capacity_;
        void resize(std::size_t);
        void needrealloc(std::size_t);
    public:
        Collection();
        Collection(const Collection&);
        Collection(Collection&&);
        Collection& operator=(const Collection&);
        Collection& operator=(Collection&&);
        ~Collection();

        void swap(Collection&) noexcept;

        std::size_t size() const {return size_;};

        Shape* operator[](const std::size_t);

        void append(Shape*);
        double metric();
        void pop(const std::size_t);
};