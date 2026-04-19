#include <iostream>
#include <cmath>
#include <algorithm>
#include <string>

#include "include/triangles.hpp"

// ── Constructors ─────────────────────────────────────────────────────────────

Triangle::Triangle() {}

Triangle::Triangle(Point2D t1, Point2D t2, Point2D t3)
    : _t1(t1), _t2(t2), _t3(t3) {}

// ── Setters ──────────────────────────────────────────────────────────────────

void Triangle::SetT1(Point2D t1) { _t1 = t1; }
void Triangle::SetT2(Point2D t2) { _t2 = t2; }
void Triangle::SetT3(Point2D t3) { _t3 = t3; }

// ── Private helper ────────────────────────────────────────────────────────────

void Triangle::getSides(float& a, float& b, float& c) const
{
    a = Point2D::distance(_t1, _t2);
    b = Point2D::distance(_t2, _t3);
    c = Point2D::distance(_t1, _t3);
    // Sort ascending so Pythagoras check is always a²+b²==c²
    if (a > b) std::swap(a, b);
    if (b > c) std::swap(b, c);
    if (a > b) std::swap(a, b);
}

// ── Type determination ────────────────────────────────────────────────────────

std::string Triangle::getType() const
{
    float a, b, c;
    getSides(a, b, c);

    const float EPS = 1e-4f;

    bool ab = std::fabs(a - b) < EPS;
    bool bc = std::fabs(b - c) < EPS;

    // sama sisi: all three sides equal
    if (ab && bc)
        return "sama sisi";

    // siku-siku: a² + b² == c²  (sides already sorted ascending)
    if (std::fabs(a * a + b * b - c * c) < EPS * c * c * 10)
        return "siku-siku";

    // sama kaki: exactly two sides equal
    if (ab || bc || std::fabs(a - c) < EPS)
        return "sama kaki";

    // sembarang: no sides equal, not right-angled
    return "sembarang";
}

void Triangle::TriangleType() const
{
    std::cout << getType() << std::endl;
}
