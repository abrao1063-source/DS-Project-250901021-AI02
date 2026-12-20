#include "star_loader.h"
#include "linked_list.h"
#include "geometry.h"
#include <iostream>
#include <cmath>

int main() {
    vector<Star> stars = loadStars("data/hygdata_v41.csv");
    cout << "Loaded " << stars.size() << " stars\n";

    LinkedList list;
    for (const Star& s : stars) list.insert(s);
    cout << "List size: " << list.size() << "\n";

    // Use the first star (the Sun) as the center
    const Star& c = stars[0];
    cout << "Center: id " << c.id << " " << c.name << "\n";

    Star near;
    if (list.nearest(c.x, c.y, c.z, near, c.id))
        cout << "Nearest star: id " << near.id << " " << near.name
             << ", distance " << sqrt(distSq(near, c.x, c.y, c.z)) << " parsecs\n";
    
    vector<Star> inRange = list.radiusSearch(c.x, c.y, c.z, 5.0, c.id);
    cout << "Stars within 5 parsecs: " << inRange.size() << "\n";
}