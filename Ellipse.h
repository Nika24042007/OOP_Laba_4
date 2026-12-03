#pragma once
#include <ostream>
#include <iostream> 
#include "Shape.h"

class Ellipse: public Shape{
    private:
        double a_;
        double b_;
    public:
        Ellipse()= default;
        Ellipse (double, double);
        Ellipse(const Ellipse&);
        Ellipse(Ellipse&&) noexcept;
        Ellipse& operator=(const Ellipse&);
        Ellipse& operator=(Ellipse&&);
        ~Ellipse() override =default;
        Ellipse* clone() const override;

        void swap(Ellipse&) noexcept;
        double metric() const override;
        bool containsPoint(const Shape::Point& p) const override;

        void read(std::istream& is) override;
        void print(std::ostream& os) const override;
        
        bool isCircle() const{return std::abs(a_-b_)<eps;};
};