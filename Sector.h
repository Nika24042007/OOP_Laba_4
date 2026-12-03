#pragma once
#include <ostream>
#include <iostream>
#include <cmath>
#include "Shape.h"

class Sector: public Shape{
    private:
        double r_;
        double angle_;
    public:
        Sector()= default;
        Sector (double, double);
        Sector(const Sector&);
        Sector(Sector&&) noexcept;
        Sector& operator=(const Sector&);
        Sector& operator=(Sector&&);
        ~Sector() override =default;
        Sector* clone() const override;

        void swap(Sector&) noexcept;
        double metric() const override;
        bool containsPoint(const Shape::Point& p) const override;

        void read(std::istream& is) override;
        void print(std::ostream& os) const override;
        
        bool isSemicircle()  const{return std::abs(angle_ - pi)<eps;};
};