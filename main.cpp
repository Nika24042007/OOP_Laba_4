#include <iostream>
#include <sstream>
#include <memory>
#include "Circle.h"
#include "Ellipse.h"
#include "Sector.h"
#include "Collection.h"

int main() {
    Circle c1(5.0);
    Ellipse e1(3.0, 4.0);
    Sector s1(2.0, 1.5);
    
    std::cout << c1 << "\n";
    std::cout << e1 << "\n";
    std::cout << s1 << "\n\n";
    
    std::cout << "Circle metric: " << c1.metric() << "\n";
    std::cout << "Ellipse metric: " << e1.metric() << "\n";
    std::cout << "Sector metric: " << s1.metric() << "\n\n";
    
    double area = c1;
    std::cout << "Circle as double: " << area << "\n\n";
 
    Circle c2(5.0);
    std::cout << "c1 == c2: " << (c1 == c2 ? "true" : "false") << "\n";
    std::cout << "c1 == e1: " << (c1 == e1 ? "true" : "false") << "\n\n";
    Shape::Point p1{3.0, 4.0};
    Shape::Point p2{6.0, 0.0};
    std::cout << "Point(3,4) in Circle(5): " << (c1.containsPoint(p1) ? "true" : "false") << "\n";
    std::cout << "Point(6,0) in Circle(5): " << (c1.containsPoint(p2) ? "true" : "false") << "\n\n";
    
    std::cout << "Circle radius: " << c1.radius() << "\n";
    std::cout << "Ellipse isCircle: " << (e1.isCircle() ? "true" : "false") << "\n";
    std::cout << "Sector isSemicircle: " << (s1.isSemicircle() ? "true" : "false") << "\n\n";
    
    Shape* shapes[] = {&c1, &e1, &s1};
    for (Shape* shape : shapes) {
        std::cout << *shape << " -> metric: " << shape->metric() << "\n";
    }
    std::cout << "\n";
    
    Collection coll;
    coll.append(new Circle(2.0));
    coll.append(new Ellipse(1.0, 2.0));
    coll.append(new Sector(3.0, 0.5));
    
    std::cout << "Collection size: " << coll.size() << "\n";
    std::cout << "Total metric: " << coll.metric() << "\n";
    
    for (std::size_t i = 0; i < coll.size(); ++i) {
        std::cout << "  [" << i << "] " << *coll[i] << "\n";
    }
    std::cout << "\n";
    
    for (std::size_t i = 0; i < coll.size(); ++i) {
        Shape* shape = coll[i];
        if (dynamic_cast<Circle*>(shape)) {
            std::cout << "  [" << i << "] is Circle, radius: " 
                      << dynamic_cast<Circle*>(shape)->radius() << "\n";
        } else if (dynamic_cast<Ellipse*>(shape)) {
            std::cout << "  [" << i << "] is Ellipse, isCircle: " 
                      << (dynamic_cast<Ellipse*>(shape)->isCircle() ? "true" : "false") << "\n";
        } else if (dynamic_cast<Sector*>(shape)) {
            std::cout << "  [" << i << "] is Sector, isSemicircle: " 
                      << (dynamic_cast<Sector*>(shape)->isSemicircle() ? "true" : "false") << "\n";
        }
    }
    std::cout << "\n";
    
    std::cout << "Before pop: size = " << coll.size() << "\n";
    coll.pop(1);
    std::cout << "After pop(1): size = " << coll.size() << "\n";
    for (std::size_t i = 0; i < coll.size(); ++i) {
        std::cout << "  [" << i << "] " << *coll[i] << "\n";
    }
    std::cout << "\n";
    
    std::istringstream iss("10.0");
    Circle c3;
    iss >> c3;
    std::cout << "Read Circle: " << c3 << "\n";
    std::cout << "Metric: " << c3.metric() << "\n\n";
    return 0;
}