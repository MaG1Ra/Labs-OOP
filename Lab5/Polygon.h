#ifndef LABS_OOP_POLYGON_H
#define LABS_OOP_POLYGON_H

#include <iostream>
#include <type_traits>

template <typename T>
struct Point {
    T x;
    T y;
};

template <typename T, std::size_t Vertices>
class Polygon;

template <typename T, std::size_t Vertices>
void translate(Polygon<T, Vertices>& polygon, T dx, T dy);

template <typename T, std::size_t Vertices>
class Polygon {
    static_assert(Vertices >= 3, "A polygon needs at least three vertices");
    static_assert(std::is_arithmetic<T>::value&& !std::is_same<T, bool>::value,
                  "Coordinates must be numbers other than bool");
    Point<T> points_[Vertices];
    static std::size_t totalPolygonsDefined;
    friend void translate<T, Vertices>(Polygon& polygon, T dx, T dy);
public:
    explicit Polygon(const Point<T> (&points)[Vertices]);
    Polygon(const Polygon& other);
    Polygon& operator=(const Polygon& other);

    const Point<T>& vertex(std::size_t index) const;
    long double area() const;
    static std::size_t getTotalPolygonsDefined();


};

template <typename T, std::size_t Vertices>
bool calculateCentroid(const Polygon<T, Vertices>& polygon, Point<long double>& centroid);

template <typename T, std::size_t Vertices>
void printPolygon(std::ostream& out, const Polygon<T, Vertices>& polygon);

#endif //LABS_OOP_POLYGON_H