#pragma once
#include <cmath>

// Zadanie 1: struktura Point2D (fromPolar) + operatory + i *

struct Point2D
{
    Point2D (double newX, double newY) : x{newX}, y{newY} {}

    static Point2D fromPolar(double r, double fi) {
        double newX = r * cos(fi);
        double newY = r * sin(fi);
        return Point2D{newX, newY};
    }

    double x,y;
};

Point2D operator+(const Point2D& p1, const Point2D& p2) {
    return Point2D{p1.x + p2.x, p1.y + p2.y};
}
double operator*(const Point2D& p1, const Point2D& p2) {
    return (p1.x * p2.x) + (p1.y * p2.y);
}
