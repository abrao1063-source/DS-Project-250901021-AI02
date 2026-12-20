#include "linked_list.h"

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
LinkedList::~LinkedList(){
    for (Node* n = head; n != nullptr; ) {
        Node* next = n->next;
        delete n;
        n = next;
    }
}