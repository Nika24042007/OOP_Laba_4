#include <ostream>
#include <iostream>
#include <cmath>
#include "Sector.h"

Sector::Sector(double r, double angle): r_(r), angle_(angle) {}

Sector::Sector(const Sector& other): Shape(), r_(other.r_),angle_(other.angle_){}

Sector::Sector(Sector&& other) noexcept:Shape(), r_(other.r_),angle_(other.angle_){
    other.r_ = 0;
    other.angle_ = 0;
}

Sector& Sector::operator=(const Sector& other){
    if(this != &other){
        Sector tmp(other);
        swap(tmp);
    }
    return *this;
}

void Sector::swap(Sector& other) noexcept{
    std::swap(r_, other.r_);
    std::swap(angle_, other.angle_);
}

Sector& Sector::operator=(Sector&& other){
    if(this != &other){
        r_ = other.r_;
        angle_ = other.angle_;
        other.r_ = 0;
        other.angle_ = 0;
    }
    return *this;
}

Sector* Sector::clone() const{
    return new Sector(*this);
}

double Sector::metric() const{
    return angle_*(pow(r_,2)/2);
}

void Sector::print(std::ostream& os) const{
    os<<"Sector: r= "<<r_<<",angle= "<<angle_;
}

void Sector::read(std::istream& is) {
    is >> r_>>angle_;
}

bool Sector::containsPoint(const Shape::Point& p) const{
    if (p.x * p.x + p.y * p.y > r_ * r_) {
        return false;
    }
    double angle = std::atan2(p.y, p.x);
    if (angle < 0) {
        angle += 2 * pi;
    }
    return angle <= angle_;
}