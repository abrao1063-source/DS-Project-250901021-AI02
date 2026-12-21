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