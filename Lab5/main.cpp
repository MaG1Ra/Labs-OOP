#include "Polygon.h"

#include <fstream>
#include <iostream>

template <std::size_t Vertices>
bool readAndPrintPolygon(std::istream& input, int number) {
    Point<double> points[Vertices]{};
    for (auto& point : points) {
        if (!(input >> point.x >> point.y)) {
            std::cerr << "Missing or invalid coordinates for polygon " << number << '\n';
            return false;
        }
    }

    Polygon<double, Vertices> polygon(points);

    std::cout << number << ". ";
    printPolygon(std::cout, polygon);
    std::cout << "   Area: " << polygon.area() << '\n';

    Point<long double> centroid{};
    if (calculateCentroid(polygon, centroid)) {
        std::cout << "   Centroid: (" << centroid.x << ", " << centroid.y << ")\n";
    } else {
        std::cout << "   Centroid: undefined (zero area)\n";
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

    const int polygonCount = 10;
    for (int number = 1; number <= polygonCount; ++number) {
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
                std::cerr << "Expected 3 or 4 vertices for polygon " << number << '\n';
                return 1;
        }
        if (!read) {
            return 1;
        }
    }

    std::cout << "Triangles defined: " << Polygon<double, 3>::getTotalPolygonsDefined() << '\n'
              << "Quadrilaterals defined: " << Polygon<double, 4>::getTotalPolygonsDefined() << '\n';
    return 0;
}