#include "Polygon.h"

namespace {

    template <typename T>
    long double crossProduct(const Point<T>& origin, const Point<T>& a, const Point<T>& b) {
        const long double ax = static_cast<long double>(a.x) - origin.x;
        const long double ay = static_cast<long double>(a.y) - origin.y;
        const long double bx = static_cast<long double>(b.x) - origin.x;
        const long double by = static_cast<long double>(b.y) - origin.y;
        return ax * by - ay * bx;
    }

} // namespace

template <typename T, std::size_t Vertices>
std::size_t Polygon<T, Vertices>::totalPolygonsDefined = 0;

template <typename T, std::size_t Vertices>
Polygon<T, Vertices>::Polygon(const Point<T> (&points)[Vertices]) {
    for (std::size_t i = 0; i < Vertices; ++i) {
        points_[i] = points[i];
    }
    ++totalPolygonsDefined;
}

template <typename T, std::size_t Vertices>
Polygon<T, Vertices>::Polygon(const Polygon& other) : Polygon(other.points_) {}

template <typename T, std::size_t Vertices>
Polygon<T, Vertices>& Polygon<T, Vertices>::operator=(const Polygon& other) = default;

template <typename T, std::size_t Vertices>
const Point<T>& Polygon<T, Vertices>::vertex(std::size_t index) const {
    return points_[index];
}

template <typename T, std::size_t Vertices>
long double Polygon<T, Vertices>::area() const {
    long double signedDoubleArea = 0;
    for (std::size_t i = 1; i + 1 < Vertices; ++i) {
        signedDoubleArea += crossProduct(points_[0], points_[i], points_[i + 1]);
    }
    return (signedDoubleArea < 0 ? -signedDoubleArea : signedDoubleArea) / 2;
}

template <typename T, std::size_t Vertices>
std::size_t Polygon<T, Vertices>::getTotalPolygonsDefined() {
    return totalPolygonsDefined;
}

template class Polygon<int, 3>;
template class Polygon<int, 4>;
template class Polygon<int, 5>;
template class Polygon<double, 3>;