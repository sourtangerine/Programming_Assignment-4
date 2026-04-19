#ifndef __TRIANGLES_HPP__
#define __TRIANGLES_HPP__

#include "point2d.hpp"
#include <string>

/*
Class Triangle memuat 3 titik Point2D yang membentuk sebuah segitiga.
Method TriangleType() mencetak tipe segitiga:
  - "sama sisi"  : ketiga sisi sama panjang
  - "sama kaki"  : tepat dua sisi sama panjang
  - "siku-siku"  : memenuhi teorema Pythagoras
  - "sembarang"  : tidak memenuhi kriteria di atas
*/

class Triangle {
    private:
        Point2D _t1, _t2, _t3;

        // Returns the three side lengths sorted ascending
        void getSides(float& a, float& b, float& c) const;

    public:
        Triangle();
        Triangle(Point2D t1, Point2D t2, Point2D t3);

        void SetT1(Point2D t1);
        void SetT2(Point2D t2);
        void SetT3(Point2D t3);

        Point2D GetT1() const { return _t1; }
        Point2D GetT2() const { return _t2; }
        Point2D GetT3() const { return _t3; }

        std::string getType() const;
        void TriangleType() const;
};

#endif
