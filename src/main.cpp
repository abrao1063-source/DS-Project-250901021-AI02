#include "star_loader.h"
#include "linked_list.h"
#include "grid.h"
#include "kdtree.h"
#include "geometry.h"
#include "benchmark.h"
#include <cmath>
#include <cstdlib>
#include <iostream>

// Asks for a number and repeats until it is between low and high
double ask(const string& question, double low, double high) {
    double value;
    while (true) {
        cout << question;
        if (cin >> value && value >= low && value <= high) return value;
        if (cin.eof()) exit(0);
        cin.clear();                 // forget the error
        cin.ignore(10000, '\n');     // throw away the rest of the line
        cout << "Please enter a number from " << low << " to " << high << "\n";
    }
}

// Fills q with the search point. A star keeps its id, so the search skips it.
// A plain point gets id -1, so nothing is skipped.
bool askPoint(const vector<Star>& stars, Star& q) {
    if (ask("Search around: 1 = a star id, 2 = a point x y z: ", 1, 2) < 2) {
        int id = (int)ask("Star id: ", 0, 1e6);
        for (const Star& s : stars)
            if (s.id == id) { q = s; return true; }
        cout << "No usable star has this id\n";
        return false;
    }
    q.id = -1;
    q.x = ask("x: ", -1e6, 1e6);
    q.y = ask("y: ", -1e6, 1e6);
    q.z = ask("z: ", -1e6, 1e6);
    return true;
}

void printStar(const Star& s, const Star& q) {
    cout << "  id " << s.id << "  " << (s.name.empty() ? "(no name)" : s.name)
         << "  distance " << sqrt(distSq(s, q.x, q.y, q.z)) << " pc\n";
}

// These two work with any of the three structures
template <class Structure>
void showNearest(const string& name, const Structure& s, const Star& q) {
    Star result;
    bool found = false;
    double ms = timeMs([&] { found = s.nearest(q.x, q.y, q.z, result, q.id); });
    cout << name << " (" << ms << " ms):\n";
    if (found) printStar(result, q);
}

template <class Structure>
vector<Star> showRadius(const string& name, const Structure& s, const Star& q, double r) {
    vector<Star> found;
    double ms = timeMs([&] { found = s.radiusSearch(q.x, q.y, q.z, r, q.id); });
    cout << name << " (" << ms << " ms): " << found.size() << " stars\n";
    return found;
}

int main() {
    // Stars with unknown distance are stored 100,000 parsecs away; leave them out
    vector<Star> stars;
    for (const Star& s : loadStars("data/hygdata_v41.csv"))
        if (distSq(s, 0, 0, 0) <= 50000.0 * 50000.0) stars.push_back(s);
    if (stars.empty()) return 1;

    LinkedList list;
    for (const Star& s : stars) list.insert(s);
    Grid grid;
    grid.build(stars);
    KDTree tree;
    tree.build(stars);
    cout << "Loaded " << stars.size() << " stars into all three structures\n";

    while (true) {
        cout << "\n1. Nearest star\n2. Stars in a radius\n3. Run benchmark\n0. Exit\n";
        int choice = (int)ask("Choice: ", 0, 3);
        if (choice == 0) return 0;
        if (choice == 3) { runBenchmark(stars); continue; }

        Star q;
        if (!askPoint(stars, q)) continue;
        if (choice == 1) {
            showNearest("Linked list", list, q);
            showNearest("Grid", grid, q);
            showNearest("KD-tree", tree, q);
        } else {
            double r = ask("Radius in parsecs: ", 0, 1e6);
            showRadius("Linked list", list, q, r);
            showRadius("Grid", grid, q, r);
            vector<Star> found = showRadius("KD-tree", tree, q, r);
            cout << "Some of them (up to 10):\n";
            for (size_t i = 0; i < found.size() && i < 10; i++) printStar(found[i], q);
        }
    }
}