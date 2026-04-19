#include <iostream>
#include <string>
#include <vector>
#include <cmath>

#include "include/point2d.hpp"
#include "include/triangles.hpp"

using namespace std;

int main(int argc, char ** argv)
{
    vector<Triangle> triangles;

    /*------------------------------------------------------------------
      Baca input: setiap segitiga terdiri dari 3 baris, masing-masing
      berisi nilai x dan y untuk satu titik.
      Format per baris: x y
      Program berhenti membaca saat EOF atau input habis.
    ------------------------------------------------------------------*/
    float x1, y1, x2, y2, x3, y3;
    while (cin >> x1 >> y1 >> x2 >> y2 >> x3 >> y3)
    {
        Point2D p1(x1, y1, 0);
        Point2D p2(x2, y2, 0);
        Point2D p3(x3, y3, 0);
        triangles.push_back(Triangle(p1, p2, p3));
    }

    /*------------------------------------------------------------------
      Cetak tipe setiap segitiga:
        "sama sisi"  - ketiga sisi sama panjang
        "sama kaki"  - tepat dua sisi sama panjang
        "siku-siku"  - memenuhi teorema Pythagoras
        "sembarang"  - tidak ada sisi yang sama dan bukan siku-siku
    ------------------------------------------------------------------*/
    for (size_t i = 0; i < triangles.size(); i++)
    {
        triangles[i].TriangleType();
    }

    return 0;
}
