#include "star_loader.h"
#include "linked_list.h"
#include "grid.h"
#include "kdtree.h"
#include "geometry.h"
#include <iostream>
#include <chrono>
#include <cmath>

int main() {
    vector<Star> all = loadStars("data/hygdata_v41.csv");

    // Stars with unknown distance sit at a far placeholder spot; leave them out
    vector<Star> stars;
    for (const Star& s : all)
        if (s.x * s.x + s.y * s.y + s.z * s.z <= 2.5e9) stars.push_back(s);
    cout << "Loaded " << all.size() << ", using " << stars.size() << " stars\n";

    LinkedList list;
    for (const Star& s : stars) list.insert(s);

    Grid grid;
    grid.build(stars);
    grid.printInfo();
    cout << "Grid holds " << grid.size() << " stars\n";

    KDTree kdt;
    kdt.build(stars);
    cout << "KD-tree holds " << kdt.size() << " stars\n";

    // ── nearest-star check: all three must agree ──────────────────────────────
    const Star& c = stars[0];
    Star a, b, k;
    list.nearest(c.x, c.y, c.z, a, c.id);
    grid.nearest(c.x, c.y, c.z, b, c.id);
    kdt.nearest (c.x, c.y, c.z, k, c.id);
    cout << "Nearest to stars[0]: list=" << a.id
         << " grid=" << b.id
         << " kdt="  << k.id;
    if (a.id == b.id && b.id == k.id) cout << "  OK\n";
    else                               cout << "  MISMATCH\n";

    // Check a few more query points
    bool allMatch = true;
    for (int i = 1; i < 10; i++) {
        const Star& q = stars[i];
        Star la, gr, kd;
        list.nearest(q.x, q.y, q.z, la, q.id);
        grid.nearest(q.x, q.y, q.z, gr, q.id);
        kdt.nearest (q.x, q.y, q.z, kd, q.id);
        if (la.id != gr.id || gr.id != kd.id) {
            cout << "Nearest mismatch for query " << i
                 << ": list=" << la.id << " grid=" << gr.id << " kdt=" << kd.id << "\n";
            allMatch = false;
        }
    }
    if (allMatch) cout << "Nearest-star checks (10 queries): all match\n";

    // ── radius-search check: counts must agree ────────────────────────────────
    bool countMatch = true;
    for (int i = 0; i < 10; i++) {
        const Star& q = stars[i];
        size_t nl = list.radiusSearch(q.x, q.y, q.z, 5.0, q.id).size();
        size_t ng = grid.radiusSearch(q.x, q.y, q.z, 5.0, q.id).size();
        size_t nk =  kdt.radiusSearch(q.x, q.y, q.z, 5.0, q.id).size();
        if (nl != ng || ng != nk) {
            cout << "Radius mismatch for query " << i
                 << ": list=" << nl << " grid=" << ng << " kdt=" << nk << "\n";
            countMatch = false;
        }
    }
    if (countMatch) cout << "Radius-search checks (10 queries, r=5): all match\n";

    // ── timing: 200 radius searches ───────────────────────────────────────────
    size_t totalList = 0, totalGrid = 0, totalKdt = 0;
    auto t0 = chrono::steady_clock::now();
    for (int i = 0; i < 200; i++)
        totalList += list.radiusSearch(stars[i].x, stars[i].y, stars[i].z, 5.0, stars[i].id).size();
    auto t1 = chrono::steady_clock::now();
    for (int i = 0; i < 200; i++)
        totalGrid += grid.radiusSearch(stars[i].x, stars[i].y, stars[i].z, 5.0, stars[i].id).size();
    auto t2 = chrono::steady_clock::now();
    for (int i = 0; i < 200; i++)
        totalKdt  +=  kdt.radiusSearch(stars[i].x, stars[i].y, stars[i].z, 5.0, stars[i].id).size();
    auto t3 = chrono::steady_clock::now();

    cout << "200 radius searches (r = 5)\n";
    cout << "  list: " << totalList << " results, "
         << chrono::duration<double, milli>(t1 - t0).count() << " ms\n";
    cout << "  grid: " << totalGrid << " results, "
         << chrono::duration<double, milli>(t2 - t1).count() << " ms\n";
    cout << "  kdt:  " << totalKdt  << " results, "
         << chrono::duration<double, milli>(t3 - t2).count() << " ms\n";
}
