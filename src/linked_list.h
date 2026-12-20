#pragma once
#include <vector>
#include "star_loader.h"
using namespace std;

struct Node {
    Star star;
    Node* next;
};

class LinkedList {
private:
    Node* head;     // first node (nullptr when the list is empty)
    size_t count;   // how many stars we hold

public:
    LinkedList();
    LinkedList(const LinkedList&) = delete;              // copying forbidden
    LinkedList& operator=(const LinkedList&) = delete;   // assignment forbidden
    void insert(const Star& s);
    size_t size() const;
    // Closest star to a point. Skips the star whose id is excludeId.
    bool nearest(double x, double y, double z, Star& result, int excludeId = -1) const;
    // All stars within distance r of a point. Skips excludeId.
    vector<Star> radiusSearch(double x, double y, double z, double r, int excludeId = -1) const;
    ~LinkedList();
};