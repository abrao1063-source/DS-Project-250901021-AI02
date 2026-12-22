#include "grid.h"
#include "geometry.h"
#include <cmath>
#include <iostream>

Grid::Grid() {
    cells = nullptr;
    totalCells = 0;
    nx = ny = nz = 0;
    minX = minY = minZ = 0;
    cellSize = 1;
    count = 0;
}

int Grid::cellCoord(double v, double minV, int n) const {
    double t = (v - minV) / cellSize;
    if (t < 0) return 0;
    int c = (int)t;
    if (c > n - 1) c = n - 1;
    return c;
}

size_t Grid::cellIndex(int cx, int cy, int cz) const {
    return (size_t)cz * nx * ny + (size_t)cy * nx + cx;
}

void Grid::clear() {
    for (size_t i = 0; i < totalCells; i++) {
        Node* n = cells[i];
        while (n != nullptr) {
            Node* next = n->next;
            delete n;
            n = next;
        }
    }
    delete[] cells;
    cells = nullptr;
    totalCells = 0;
    count = 0;
}

Grid::~Grid() {
    clear();
}

void Grid::build(const vector<Star>& stars, double size) {
    clear();
    if (stars.empty()) return;

    // Step 1: smallest and largest value on each axis
    double maxX, maxY, maxZ;
    minX = maxX = stars[0].x;
    minY = maxY = stars[0].y;
    minZ = maxZ = stars[0].z;
    for (const Star& s : stars) {
        if (s.x < minX) minX = s.x;
        if (s.x > maxX) maxX = s.x;
        if (s.y < minY) minY = s.y;
        if (s.y > maxY) maxY = s.y;
        if (s.z < minZ) minZ = s.z;
        if (s.z > maxZ) maxZ = s.z;
    }

    // Step 2: cell size = side of a cube that holds about one star
    if (size <= 0) {
        double volume = (maxX - minX) * (maxY - minY) * (maxZ - minZ);
        size = cbrt(volume / stars.size());
        if (size <= 0) size = 1.0;      // flat data (volume 0): use a safe size
    }
    cellSize = size;

    // Step 3: how many pieces on each ruler (+1 so the max value has a cell)
    nx = (int)((maxX - minX) / cellSize) + 1;
    ny = (int)((maxY - minY) / cellSize) + 1;
    nz = (int)((maxZ - minZ) / cellSize) + 1;

        // Step 4: make the row of boxes, all empty
    double total = (double)nx * ny * nz;
    if (total > 20000000.0) {
        cerr << "Grid too large (" << total << " cells). Use a bigger cell size.\n";
        nx = ny = nz = 0;
        return;
    }
    totalCells = (size_t)total;
    cells = new Node*[totalCells];
    for (size_t i = 0; i < totalCells; i++) cells[i] = nullptr;

    // Step 5: put every star into its cell
    for (const Star& s : stars) {
        int cx = cellCoord(s.x, minX, nx);
        int cy = cellCoord(s.y, minY, ny);
        int cz = cellCoord(s.z, minZ, nz);
        size_t idx = cellIndex(cx, cy, cz);

        Node* n = new Node;
        n->star = s;
        n->next = cells[idx];    // same front-insert as LinkedList::insert
        cells[idx] = n;
        count++;
    }
}

void Grid::printInfo() const {
    cout << "Grid: " << nx << " x " << ny << " x " << nz
         << " = " << (double)nx * ny * nz << " cells, cell size "
         << cellSize << ", min (" << minX << ", " << minY << ", " << minZ << ")\n";
}