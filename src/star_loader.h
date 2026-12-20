#pragma once
#include <string>
#include <vector>
using namespace std;

// One star record from the HYG catalog
struct Star {
    int id;          // unique star number
    string name;     // proper name (can be empty)
    double x, y, z;  // position in 3D space
    double mag;      // brightness (smaller = brighter)
};

// Reads the CSV file and returns all stars.
// limit = 0 means load everything.
vector<Star> loadStars(const string& path, size_t limit = 0);