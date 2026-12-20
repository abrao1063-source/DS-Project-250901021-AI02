#include "star_loader.h"
#include <iostream>

int main() {
    vector<Star> stars = loadStars("data/hygdata_v41.csv");
    cout << "Loaded " << stars.size() << " stars\n";
    for (int i = 0; i < 3 && i < (int)stars.size(); i++)
        cout << stars[i].id << " " << stars[i].name << " ("
             << stars[i].x << ", " << stars[i].y << ", " << stars[i].z
             << ") mag " << stars[i].mag << "\n";
}