#pragma once
#include <ostream>
#include <iostream> 
#include "Shape.h"

class Circle: public Shape{
    private:
        double r_;
    public:
        Circle()= default;
        Circle (double);
        Circle(const Circle&);
        Circle(Circle&&) noexcept;
        Circle& operator=(const Circle&);
        Circle& operator=(Circle&&);
        ~Circle() override =default;
        Circle* clone() const override;

        void swap(Circle&) noexcept;
        double metric() const override;
        bool containsPoint(const Shape::Point& p) const override;

        void read(std::istream& is) override;
        void print(std::ostream& os) const override;
        
        double radius() const{return r_;};
};