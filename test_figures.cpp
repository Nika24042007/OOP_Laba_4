#include <gtest/gtest.h>
#include <sstream>
#include <cmath>
#include "Circle.h"
#include "Ellipse.h"
#include "Sector.h"
#include "Collection.h"

TEST(FiguresTest, CircleMetric) {
    Circle c(5.0);
    EXPECT_NEAR(c.metric(), M_PI * 25.0, 1e-6);
}

TEST(FiguresTest, EllipseMetric) {
    Ellipse e(3.0, 4.0);
    EXPECT_NEAR(e.metric(), M_PI * 3.0 * 4.0, 1e-6);
}

TEST(FiguresTest, SectorMetric) {
    Sector s(2.0, M_PI / 2.0);
    EXPECT_NEAR(s.metric(), M_PI * 4.0 / 4.0, 1e-6);
}

TEST(FiguresTest, CircleRadius) {
    Circle c(7.5);
    EXPECT_DOUBLE_EQ(c.radius(), 7.5);
}

TEST(FiguresTest, EllipseIsCircle) {
    Ellipse e1(5.0, 5.0);
    Ellipse e2(3.0, 4.0);
    EXPECT_TRUE(e1.isCircle());
    EXPECT_FALSE(e2.isCircle());
}

TEST(FiguresTest, SectorIsSemicircle) {
    Sector s1(2.0, M_PI);
    Sector s2(2.0, M_PI / 2.0);
    EXPECT_TRUE(s1.isSemicircle());
    EXPECT_FALSE(s2.isSemicircle());
}

TEST(FiguresTest, DynamicCastCorrect) {
    Shape* shape = new Circle(5.0);
    Circle* circle = dynamic_cast<Circle*>(shape);
    EXPECT_NE(circle, nullptr);
    EXPECT_DOUBLE_EQ(circle->radius(), 5.0);
    delete shape;
}

TEST(FiguresTest, DynamicCastIncorrect) {
    Shape* shape = new Circle(5.0);
    Ellipse* ellipse = dynamic_cast<Ellipse*>(shape);
    EXPECT_EQ(ellipse, nullptr);
    delete shape;
}
TEST(FiguresTest, CollectionTotalMetric) {
    Collection coll;
    coll.append(new Circle(1.0));
    coll.append(new Ellipse(1.0, 1.0));
    coll.append(new Sector(1.0, 2.0));
    
    double expected = M_PI + M_PI + 1.0;
    EXPECT_NEAR(coll.metric(), expected, 1e-6);
}

TEST(FiguresTest, PrintContainsClassName) {
    Circle c(5.0);
    std::ostringstream oss;
    oss << c;
    std::string output = oss.str();
    EXPECT_NE(output.find("Circle"), std::string::npos);
    EXPECT_NE(output.find("r="), std::string::npos);
}

TEST(FiguresTest, ReadFromStream) {
    std::istringstream iss("10.0");
    Circle c;
    iss >> c;
    EXPECT_NEAR(c.metric(), M_PI * 100.0, 1e-6);
}

TEST(FiguresTest, EqualityByMetric) {
    Circle c1(5.0);
    Circle c2(5.0);
    Ellipse e(5.0, 5.0);
    
    EXPECT_TRUE(c1 == c2);
    EXPECT_TRUE(c1 == e);
}

TEST(FiguresTest, InequalityByMetric) {
    Circle c1(5.0);
    Circle c2(6.0);
    EXPECT_FALSE(c1 == c2);
}

TEST(FiguresTest, ConversionToDouble) {
    Circle c(5.0);
    double area = static_cast<double>(c);
    EXPECT_NEAR(area, c.metric(), 1e-6);
}

TEST(FiguresTest, CircleContainsPoint) {
    Circle c(5.0);
    Shape::Point p1{3.0, 4.0};
    Shape::Point p2{6.0, 0.0};
    Shape::Point p3{0.0, 0.0};
    
    EXPECT_TRUE(c.containsPoint(p1));
    EXPECT_FALSE(c.containsPoint(p2));
    EXPECT_TRUE(c.containsPoint(p3));
}

TEST(FiguresTest, EllipseContainsPoint) {
    Ellipse e(3.0, 4.0);
    Shape::Point p1{2.0, 2.0};
    Shape::Point p2{4.0, 0.0};
    
    EXPECT_TRUE(e.containsPoint(p1));
    EXPECT_FALSE(e.containsPoint(p2));
}

TEST(FiguresTest, SectorContainsPoint) {
    Sector s(5.0, M_PI / 2.0);
    Shape::Point p1{3.0, 3.0};
    Shape::Point p2{-3.0, 3.0};
    
    EXPECT_TRUE(s.containsPoint(p1));
    EXPECT_FALSE(s.containsPoint(p2));
}

TEST(FiguresTest, EmptyCollection) {
    Collection coll;
    EXPECT_EQ(coll.size(), 0);
    EXPECT_DOUBLE_EQ(coll.metric(), 0.0);
}

TEST(FiguresTest, NoMemoryLeak) {
    Shape* shape = new Circle(5.0);
    delete shape;
    SUCCEED();
}

TEST(FiguresTest, CollectionPop) {
    Collection coll;
    coll.append(new Circle(1.0));
    coll.append(new Ellipse(2.0, 3.0));
    coll.append(new Sector(4.0, 0.5));
    
    EXPECT_EQ(coll.size(), 3);
    coll.pop(1);
    EXPECT_EQ(coll.size(), 2);
    
    EXPECT_NE(dynamic_cast<Circle*>(coll[0]), nullptr);
    EXPECT_NE(dynamic_cast<Sector*>(coll[1]), nullptr);
}