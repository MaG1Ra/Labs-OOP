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

template <typename T, std::size_t Vertices>
void translate(Polygon<T, Vertices>& polygon, T dx, T dy) {
    for (auto& point : polygon.points_) {
        point.x += dx;
        point.y += dy;
    }
}

template void translate<int, 3>(Polygon<int, 3>&, int, int);
template void translate<int, 4>(Polygon<int, 4>&, int, int);
template void translate<int, 5>(Polygon<int, 5>&, int, int);
template void translate<double, 3>(Polygon<double, 3>&, double, double);

namespace {

template <typename T>
long double centroidAndDoubleArea(const Point<T>* points, std::size_t count, Point<long double>& centroid) {
    if (count < 3) {
        return 0;
    }

    const auto& origin = points[0];
    long double totalWeight = 0;
    long double weightedX = 0;
    long double weightedY = 0;

    for (std::size_t i = 1; i + 1 < count; ++i) {
        const auto& a = points[i];
        const auto& b = points[i + 1];
        const long double weight = crossProduct(origin, a, b);
        totalWeight += weight;
        weightedX += weight * ((static_cast<long double>(a.x) - origin.x)
                             + (static_cast<long double>(b.x) - origin.x));
        weightedY += weight * ((static_cast<long double>(a.y) - origin.y)
                             + (static_cast<long double>(b.y) - origin.y));
    }

    if (totalWeight != 0) {
        centroid = {origin.x + weightedX / (3 * totalWeight),
                    origin.y + weightedY / (3 * totalWeight)};
    }
    return totalWeight;
}

} // namespace

template <typename T, std::size_t Vertices>
bool calculateCentroid(const Polygon<T, Vertices>& polygon,
                       Point<long double>& centroid) {
    return centroidAndDoubleArea(&polygon.vertex(0), Vertices, centroid) != 0;
}

bool calculateGeometry(const std::vector<Point<double>>& points,
                       long double& area, Point<long double>& centroid) {
    const auto weight = centroidAndDoubleArea(points.data(), points.size(), centroid);
    area = (weight < 0 ? -weight : weight) / 2;
    return weight != 0;
}

void printPolygon(std::ostream& out, const std::vector<Point<double>>& points) {
    out << "Polygon with " << points.size() << " vertices:";
    for (const auto& point : points) {
        out << " (" << point.x << ", " << point.y << ')';
    }
    out << '\n';
}

void translate(std::vector<Point<double>>& points, double dx, double dy) {
    for (auto& point : points) {
        point.x += dx;
        point.y += dy;
    }
}

template bool calculateCentroid<int, 3>(const Polygon<int, 3>&, Point<long double>&);
template bool calculateCentroid<int, 4>(const Polygon<int, 4>&, Point<long double>&);
template bool calculateCentroid<int, 5>(const Polygon<int, 5>&, Point<long double>&);
template bool calculateCentroid<double, 3>(const Polygon<double, 3>&, Point<long double>&);

namespace {

    template <typename T, std::size_t Vertices>
    void printVertices(std::ostream& out, const Polygon<T, Vertices>& polygon) {
        for (std::size_t i = 0; i < Vertices; ++i) {
            const auto& point = polygon.vertex(i);
            out << " (" << +point.x << ", " << +point.y << ')';
        }
    }

}

template <typename T, std::size_t Vertices>
void printPolygon(std::ostream& out, const Polygon<T, Vertices>& polygon) {
    out << "Polygon with " << Vertices << " vertices:";
    printVertices(out, polygon);
    out << '\n';
}

template void printPolygon<int, 3>(std::ostream&, const Polygon<int, 3>&);
template void printPolygon<int, 4>(std::ostream&, const Polygon<int, 4>&);
template void printPolygon<int, 5>(std::ostream&, const Polygon<int, 5>&);
template void printPolygon<double, 3>(std::ostream&, const Polygon<double, 3>&);

std::size_t Polygon<double, 4>::totalPolygonsDefined = 0;

Polygon<double, 4>::Polygon(const Point<double> (&points)[4])
    : points_{points[0], points[1], points[2], points[3]} {
    ++totalPolygonsDefined;
}

Polygon<double, 4>::Polygon(const Polygon& other) : Polygon(other.points_) {}

Polygon<double, 4>& Polygon<double, 4>::operator=(const Polygon& other) = default;

const Point<double>& Polygon<double, 4>::vertex(std::size_t index) const {
    return points_[index];
}

long double Polygon<double, 4>::area() const {
    const long double signedDoubleArea =
        crossProduct(points_[0], points_[1], points_[2]) +
        crossProduct(points_[0], points_[2], points_[3]);
    return (signedDoubleArea < 0 ? -signedDoubleArea : signedDoubleArea) / 2;
}

bool Polygon<double, 4>::isConvex() const {
    const long double firstTurn = crossProduct(points_[0], points_[1], points_[2]);
    if (firstTurn == 0) {
        return false;
    }

    for (std::size_t i = 1; i < 4; ++i) {
        const long double turn = crossProduct(
            points_[i], points_[(i + 1) % 4], points_[(i + 2) % 4]);
        if (turn == 0 || (turn > 0) != (firstTurn > 0)) {
            return false;
        }
    }
    return true;
}

std::size_t Polygon<double, 4>::getTotalPolygonsDefined() {
    return totalPolygonsDefined;
}

template <>
void printPolygon<double, 4>(std::ostream& out, const Polygon<double, 4>& polygon) {
    out << "Quadrilateral:";
    printVertices(out, polygon);
    out << " | Convex: " << (polygon.isConvex() ? "yes" : "no") << '\n';
}

template void translate<double, 4>(Polygon<double, 4>&, double, double);
template bool calculateCentroid<double, 4>(const Polygon<double, 4>&, Point<long double>&);

PolygonReadCounter::PolygonReadCounter() : totalPolygonsRead_(0) {}

void PolygonReadCounter::recordRead() {
    ++totalPolygonsRead_;
}

std::size_t PolygonReadCounter::getTotalPolygonsRead() const {
    return totalPolygonsRead_;
}