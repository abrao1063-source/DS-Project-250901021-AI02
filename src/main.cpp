#include "star_loader.h"
#include "linked_list.h"
#include <iostream>

int main() {
    vector<Star> stars = loadStars("data/hygdata_v41.csv");
    LinkedList list;
    for (const Star& s : stars) list.insert(s);
    cout << "Loaded " << list.size() << " stars\n";

    int choice = 0;
    while (choice != 3) {
        cout << "\n=== Star Finder ===\n";
        cout << "1. Find stars near a star (by id)\n";
        cout << "2. Find stars near a point (x y z)\n";
        cout << "3. Quit\n";
        cout << "Choose: ";
        cin >> choice;

        if (choice == 1) cout << "(option 1 not built yet)\n";
        else if (choice == 2) cout << "(option 2 not built yet)\n";
    }
    cout << "Goodbye\n";
}