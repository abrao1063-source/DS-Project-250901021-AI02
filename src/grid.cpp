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