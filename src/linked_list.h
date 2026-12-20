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
    void insert(const Star& s);
    size_t size() const;
    ~LinkedList();
};