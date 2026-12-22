#pragma once
#include <vector>
#include "star_loader.h"
#include "linked_list.h"   // we reuse its Node
using namespace std;

class Grid {
private:
    Node** cells;              // the row of boxes; each box holds the head of a list of stars
    size_t totalCells;         // nx * ny * nz
    int nx, ny, nz;            // how many pieces along x, y, z
    double minX, minY, minZ;   // where the building starts (smallest value on each axis)
    double cellSize;           // side length of one cube
    size_t count;              // stars stored

    int cellCoord(double v, double minV, int n) const;   // which piece of one ruler
    size_t cellIndex(int cx, int cy, int cz) const;     // convert 3D coordinates to a single index
    void clear();

public:
    Grid();
    ~Grid();
    Grid(const Grid&) = delete;
    Grid& operator=(const Grid&) = delete;
    void build(const vector<Star>& stars, double size = 0);
    size_t size() const;
    vector<Star> radiusSearch(double x, double y, double z, double r, int excludeId = -1) const;
    bool nearest(double x, double y, double z, Star& result, int excludeId = -1) const;
    void printInfo() const;
};