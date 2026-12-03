#pragma once
#include <cmath>
#include <ostream>

class Shape{
    public:
        static constexpr double eps = 1e-6;
        static constexpr double pi = 3.14159265358979323846;
        struct Point{
            double x;
            double y;
        };
        Shape()=default;
        virtual ~Shape() =default;
        Shape(const Shape&) = delete;
        Shape(Shape&&) noexcept = delete;
        Shape& operator=(const Shape&) = delete;
        Shape& operator=(Shape&&) noexcept = delete;

        virtual Shape* clone() const = 0;
        virtual double metric() const = 0;
        virtual bool containsPoint(const Point& p) const = 0;
        
        bool operator==(const Shape&) const;
        virtual void read(std::istream& is) = 0;
        virtual void print(std::ostream& os)const = 0;

        operator double() const{
            return metric();
        }

};

inline std::ostream& operator<<(std::ostream& os, const Shape& f){
    f.print(os);
    return os;
}

inline std::istream& operator>>(std::istream& is, Shape& f){
    f.read(is);
    return is;
}

inline bool Shape::operator==(const Shape& other) const{
    return std::abs(this->metric() - other.metric()) < eps;
}