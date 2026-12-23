#include "benchmark.h"
#include "linked_list.h"
#include "grid.h"
#include "kdtree.h"
#include "geometry.h"
#include <cstdlib>
#include <fstream>
#include <iostream>
#include <new>

// Mixed operations for each structure at each N: 7,000 in total
const int NEAREST = 4000, RADIUS = 3000;
const double R = 20;    // search radius in parsecs

// Memory: every "new" in the program passes through here, so we can add up the
// bytes. Nothing is freed during a build, so bytes added = peak of that build.
static size_t bytesAllocated = 0;
void* operator new(size_t bytes) {
    bytesAllocated += bytes;
    void* p = malloc(bytes);
    if (p == nullptr) throw bad_alloc();
    return p;
}
void operator delete(void* p) noexcept { free(p); }
void operator delete(void* p, size_t) noexcept { free(p); }

// The list has insert() and the others have build(); this makes them look the same
static void build(LinkedList& list, const vector<Star>& stars) {
    for (const Star& s : stars) list.insert(s);
}
static void build(Grid& grid, const vector<Star>& stars) { grid.build(stars); }
static void build(KDTree& tree, const vector<Star>& stars) { tree.build(stars); }

// Tests one structure and writes one CSV row. Returns a sum of all the answers,
// so we can check that the three structures agree.
template <class Structure>
double testStructure(const string& name, const vector<Star>& stars, ofstream& csv) {
    size_t before = bytesAllocated;
    Structure s;
    build(s, stars);
    double memMB = (bytesAllocated - before) / (1024.0 * 1024.0);

    double buildMs = 0;                      // average of 5 builds
    for (int i = 0; i < 5; i++) {
        Structure temp;
        buildMs += timeMs([&] { build(temp, stars); }) / 5;
    }

    double sumNear = 0, sumRadius = 0;
    // Query star number i out of n, spread evenly over the data
    auto query = [&](int i, int n) -> const Star& { return stars[i * (stars.size() / n)]; };

    double nearMs = timeMs([&] {
        sumNear = 0;
        for (int i = 0; i < NEAREST; i++) {
            const Star& q = query(i, NEAREST);
            Star result;
            s.nearest(q.x, q.y, q.z, result, q.id);
            sumNear += distSq(result, q.x, q.y, q.z);
        }
    }, 200);
    double radiusMs = timeMs([&] {
        sumRadius = 0;
        for (int i = 0; i < RADIUS; i++) {
            const Star& q = query(i, RADIUS);
            sumRadius += s.radiusSearch(q.x, q.y, q.z, R, q.id).size();
        }
    }, 200);

    csv << stars.size() << "," << name << "," << buildMs << "," << nearMs << ","
        << radiusMs << "," << nearMs + radiusMs << "," << memMB << "\n";
    cout << stars.size() << "\t" << name << "\t" << buildMs << "\t" << nearMs << "\t"
         << radiusMs << "\t" << memMB << endl;
    return sumNear + sumRadius;
}

void runBenchmark(const vector<Star>& stars) {
    ofstream csv("benchmarks/benchmark.csv");
    if (!csv) { cout << "Cannot write benchmarks/benchmark.csv\n"; return; }
    csv << "n,structure,build_ms,nearest_ms,radius_ms,total_ops_ms,peak_mem_mb\n";

    cout << "Each row: " << NEAREST << " nearest + " << RADIUS << " radius (r = " << R << ")\n"
         << "N\tname\tbuild\tnearest\tradius\tmemory   (times in ms, memory in MB)\n";

    for (size_t n : {(size_t)10000, (size_t)25000, (size_t)50000, stars.size()}) {
        vector<Star> part;                   // n stars spread evenly over the file
        for (size_t i = 0; i < n; i++) part.push_back(stars[(size_t)((double)i * stars.size() / n)]);

        double a = testStructure<LinkedList>("list", part, csv);
        double b = testStructure<Grid>("grid", part, csv);
        double c = testStructure<KDTree>("kdtree", part, csv);
        cout << (a == b && b == c ? "  Same answers: yes\n" : "  Same answers: NO\n");
    }
    cout << "Saved benchmarks/benchmark.csv\n";
}