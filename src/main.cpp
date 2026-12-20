#include "star_loader.h"
#include "linked_list.h"
#include <iostream>

int main() {
    vector<Star> stars = loadStars("data/hygdata_v41.csv");
    cout << "Loaded " << stars.size() << " stars\n";

    LinkedList list;
    for (const Star& s : stars) list.insert(s);
    cout << "List size: " << list.size() << "\n";
}