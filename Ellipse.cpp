#include <ostream>
#include <iostream>
#include <cmath>
#include "Ellipse.h"

Ellipse::Ellipse(double a, double b): a_(a), b_(b) {}

Ellipse::Ellipse(const Ellipse& other): Shape(), a_(other.a_),b_(other.b_){}

Ellipse::Ellipse(Ellipse&& other) noexcept:Shape(), a_(other.a_),b_(other.b_){
    other.a_ = 0;
    other.b_ = 0;
}

Ellipse& Ellipse::operator=(const Ellipse& other){
    if(this != &other){
        Ellipse tmp(other);
        swap(tmp);
    }
    return *this;
}

void Ellipse::swap(Ellipse& other) noexcept{
    std::swap(a_, other.a_);
    std::swap(b_, other.b_);
}

Ellipse& Ellipse::operator=(Ellipse&& other){
    if(this != &other){
        a_ = other.a_;
        b_ = other.b_;
        other.a_ = 0;
        other.b_ = 0;
    }
    return *this;
}

Ellipse* Ellipse::clone() const{
    return new Ellipse(*this);
}

double Ellipse::metric() const{
    return pi*a_*b_;
}

void Ellipse::print(std::ostream& os) const{
    os<<"Ellipse: a= "<<a_<<",b= "<<b_;
}

void Ellipse::read(std::istream& is) {
    is >> a_>>b_;
}

bool Ellipse::containsPoint(const Shape::Point& p) const{
    return pow(p.x, 2)/pow(a_, 2) + pow(p.y, 2)/pow(b_, 2) <= 1;
}