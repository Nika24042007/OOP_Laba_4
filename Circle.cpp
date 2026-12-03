#include <ostream>
#include <iostream>
#include <cmath>
#include "Circle.h"

Circle::Circle(double r): r_(r) {}

Circle::Circle(const Circle& other): Shape(), r_(other.r_){}

Circle::Circle(Circle&& other) noexcept:Shape(), r_(other.r_){
    other.r_ = 0;
}

Circle& Circle::operator=(const Circle& other){
    if(this != &other){
        Circle tmp(other);
        swap(tmp);
    }
    return *this;
}

void Circle::swap(Circle& other) noexcept{
    std::swap(r_, other.r_);
}

Circle& Circle::operator=(Circle&& other){
    if(this != &other){
        r_ = other.r_;
        other.r_ = 0;
    }
    return *this;
}

Circle* Circle::clone() const{
    return new Circle(*this);
}

double Circle::metric() const{
    return pi*r_*r_;
}

void Circle::print(std::ostream& os) const{
    os<<"Circle: r="<<r_;
}

void Circle::read(std::istream& is) {
    is >> r_;
}

bool Circle::containsPoint(const Shape::Point& p) const{
    return pow(p.x, 2) + pow(p.y, 2) <= pow(r_, 2);
}