#include "linked_list.h"
#include "geometry.h"
LinkedList::LinkedList() {
    head = nullptr;
    count = 0;
}

void LinkedList::insert(const Star& s) {
    Node* n = new Node;    // 1. make a new node
    n->star = s;           // 2. put the star in it
    n->next = head;        // 3. point it at the old first node
    head = n;              // 4. it is now the first node
    count++;
}

size_t LinkedList::size() const {
    return count;
}
// Visit every node and keep the smallest distance: O(N)
bool LinkedList::nearest(double x, double y, double z, Star& result, int excludeId) const {
    bool found = false;
    double best = 0;
    for (const Node* n = head; n != nullptr; n = n->next) {
        if (n->star.id == excludeId) continue;
        double d = distSq(n->star, x, y, z);
        if (!found || d < best) {
            best = d;
            result = n->star;
            found = true;
        }
    }
    return found;
}

// Visit every node and keep those inside the radius: O(N)
vector<Star> LinkedList::radiusSearch(double x, double y, double z, double r, int excludeId) const {
    vector<Star> found;
    double r2 = r * r;                       // compare squares, no square root
    for (const Node* n = head; n != nullptr; n = n->next) {
        if (n->star.id == excludeId) continue;
        if (distSq(n->star, x, y, z) <= r2) found.push_back(n->star);
    }
    return found;
}

LinkedList::~LinkedList(){
    for (Node* n = head; n != nullptr; ) {
        Node* next = n->next;
        delete n;
        n = next;
    }
}