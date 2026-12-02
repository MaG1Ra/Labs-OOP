#include "Polygon.h"

#include <fstream>
#include <iostream>

template <std::size_t Vertices>
bool checkTranslation(Polygon<double, Vertices>& polygon,
                      const Point<double> (&original)[Vertices]) {
    const double dx = 1;
    const double dy = -1;
    translate(polygon, dx, dy);

    std::cout << "   After translation by (1, -1): ";
    printPolygon(std::cout, polygon);

    for (std::size_t i = 0; i < Vertices; ++i) {
        const auto& point = polygon.vertex(i);
        if (point.x != original[i].x + dx || point.y != original[i].y + dy) {
            return false;
        }
    }
    return true;
}

template <std::size_t Vertices>
bool readAndPrintPolygon(std::istream& input, std::size_t number) {
    Point<double> points[Vertices]{};
    for (auto& point : points) {
        if (!(input >> point.x >> point.y)) {
            std::cerr << "Missing or invalid coordinates for polygon " << number << '\n';
            return false;
        }
    }

    const auto countBefore = Polygon<double, Vertices>::getTotalPolygonsDefined();
    Polygon<double, Vertices> polygon(points);
    if (Polygon<double, Vertices>::getTotalPolygonsDefined() != countBefore + 1) {
        std::cerr << "Counter check failed for polygon " << number << '\n';
        return false;
    }

    std::cout << number << ". ";
    printPolygon(std::cout, polygon);
    std::cout << "   Area: " << polygon.area() << '\n';

    Point<long double> centroid{};
    if (calculateCentroid(polygon, centroid)) {
        std::cout << "   Centroid: (" << centroid.x << ", " << centroid.y << ")\n";
    } else {
        std::cout << "   Centroid: undefined (zero area)\n";
    }
    if (number == 1 && !checkTranslation(polygon, points)) {
        std::cerr << "Translation check failed for polygon " << number << '\n';
        return false;
    }
    return true;
}

bool readAndPrintOtherPolygon(std::istream& input, std::size_t number, int vertexCount) {
    std::vector<Point<double>> points;
    for (int i = 0; i < vertexCount; ++i) {
        Point<double> point{};
        if (!(input >> point.x >> point.y)) {
            std::cerr << "Missing or invalid coordinates for polygon " << number << '\n';
            return false;
        }
        points.push_back(point);
    }

    long double area = 0;
    Point<long double> centroid{};
    const bool hasCentroid = calculateGeometry(points, area, centroid);

    std::cout << number << ". ";
    printPolygon(std::cout, points);
    std::cout << "   Area: " << area << '\n';
    if (hasCentroid) {
        std::cout << "   Centroid: (" << centroid.x << ", " << centroid.y << ")\n";
    } else {
        std::cout << "   Centroid: undefined (zero area)\n";
    }

    if (number == 1) {
        const auto original = points;
        translate(points, 1.0, -1.0);
        std::cout << "   After translation by (1, -1): ";
        printPolygon(std::cout, points);

        for (std::size_t i = 0; i < points.size(); ++i) {
            if (points[i].x != original[i].x + 1 || points[i].y != original[i].y - 1) {
                std::cerr << "Translation check failed for polygon " << number << '\n';
                return false;
            }
        }
    }

    return true;
}

int main(int argc, char* argv[]) {
    const char* filename = argc > 1 ? argv[1] : "polygons.txt";
    std::ifstream input(filename);
    if (!input) {
        std::cerr << "Cannot open " << filename << '\n';
        return 1;
    }

    PolygonReadCounter readCounter;
    while (true) {
        input >> std::ws;
        if (input.eof() && !input.bad()) {
            break;
        }

        const std::size_t number = readCounter.getTotalPolygonsRead() + 1;
        int vertices = 0;
        if (!(input >> vertices)) {
            std::cerr << "Missing or invalid vertex count for polygon " << number << '\n';
            return 1;
        }

        bool read = false;
        switch (vertices) {
            case 3: read = readAndPrintPolygon<3>(input, number); break;
            case 4: read = readAndPrintPolygon<4>(input, number); break;
            default:
                if (vertices < 3) {
                    std::cerr << "Expected at least 3 vertices for polygon " << number << '\n';
                    return 1;
                }
                read = readAndPrintOtherPolygon(input, number, vertices);
                break;
        }
        if (!read) {
            return 1;
        }
        readCounter.recordRead();
    }

    std::cout << "Triangles defined: " << Polygon<double, 3>::getTotalPolygonsDefined() << '\n'
              << "Quadrilaterals defined: " << Polygon<double, 4>::getTotalPolygonsDefined() << '\n'
              << "Total polygons: " << readCounter.getTotalPolygonsRead() << '\n';
    return 0;
}