#include "SMIterator.h"
#include "SortedMap.h"
#include <exception>
using namespace std;

void SortedMap::resize() {
    // BC:Theta(capacity) | WC:Theta(capacity) | OC:Theta(capacity)
    int newCapacity = this->capacity * 2;
    BSTNode* newElements = new BSTNode[newCapacity];
    for (int i = 0; i < this->capacity; i++) {
        newElements[i] = this->elements[i];
    }
    for (int i = this->capacity; i < newCapacity - 1; i++) {
        newElements[i].left = i + 1;
    }
    newElements[newCapacity - 1].left = -1;
    this->firstEmpty = this->capacity;
    this->capacity = newCapacity;
    delete[] this->elements;
    this->elements = newElements;
}

int SortedMap::allocate() {
    // BC: Theta(1) | WC: Theta(1) | OC: Theta(1)
    int newPos = this->firstEmpty;
    if (newPos != -1) {
        this->firstEmpty = this->elements[this->firstEmpty].left;
    }
    return newPos;
}

void SortedMap::freeNode(int pos) {
    // BC: \Theta(1) | WC: \Theta(1) | OC: \Theta(1)
    this->elements[pos].left = this->firstEmpty;
    this->firstEmpty = pos;
}

SortedMap::SortedMap(Relation r) {
    // BC: \Theta(1) | WC: \Theta(1) | OC: \Theta(1)
    this->rel = r;
    this->capacity = 10;
    this->elements = new BSTNode[this->capacity];
    this->root = -1;
    this->numElements = 0;

    for (int i = 0; i < this->capacity - 1; i++) {
        this->elements[i].left = i + 1;
    }
    this->elements[this->capacity - 1].left = -1;
    this->firstEmpty = 0;
}

TValue SortedMap::add(TKey k, TValue v) {
    // BC: \Theta(1) | WC: \Theta(numElements) | OC: O(log(numElements))
    if (this->root == -1) {
        int pos = this->allocate();
        this->elements[pos].info = TElem(k, v);
        this->elements[pos].left = -1;
        this->elements[pos].right = -1;
        this->root = pos;
        this->numElements++;
        return NULL_TVALUE;
    }

    int current = this->root;
    int parent = -1;

    while (current != -1) {
        if (this->elements[current].info.first == k) {
            TValue oldVal = this->elements[current].info.second;
            this->elements[current].info.second = v;
            return oldVal;
        }
        parent = current;
        if (this->rel(k, this->elements[current].info.first)) {
            current = this->elements[current].left;
        } else {
            current = this->elements[current].right;
        }
    }

    if (this->firstEmpty == -1) {
        this->resize();
    }

    int newPos = this->allocate();
    this->elements[newPos].info = TElem(k, v);
    this->elements[newPos].left = -1;
    this->elements[newPos].right = -1;

    if (this->rel(k, this->elements[parent].info.first)) {
        this->elements[parent].left = newPos;
    } else {
        this->elements[parent].right = newPos;
    }

    this->numElements++;
    return NULL_TVALUE;
}

TValue SortedMap::search(TKey k) const {
    // BC: \Theta(1) | WC: \Theta(numElements) | OC: O(log(numElements))
    int current = this->root;
    while (current != -1) {
        if (this->elements[current].info.first == k) {
            return this->elements[current].info.second;
        }
        if (this->rel(k, this->elements[current].info.first)) {
            current = this->elements[current].left;
        } else {
            current = this->elements[current].right;
        }
    }
    return NULL_TVALUE;
}

TValue SortedMap::remove(TKey k) {
    // BC: \Theta(1) | WC: \Theta(numElements) | OC: O(log(numElements))
    int current = this->root;
    int parent = -1;

    while (current != -1 && this->elements[current].info.first != k) {
        parent = current;
        if (this->rel(k, this->elements[current].info.first)) {
            current = this->elements[current].left;
        } else {
            current = this->elements[current].right;
        }
    }

    if (current == -1) {
        return NULL_TVALUE;
    }

    TValue retVal = this->elements[current].info.second;

    if (this->elements[current].left != -1 && this->elements[current].right != -1) {
        int succ = this->elements[current].right;
        int succParent = current;

        while (this->elements[succ].left != -1) {
            succParent = succ;
            succ = this->elements[succ].left;
        }

        this->elements[current].info = this->elements[succ].info;
        current = succ;
        parent = succParent;
    }

    int child = -1;
    if (this->elements[current].left != -1) {
        child = this->elements[current].left;
    } else if (this->elements[current].right != -1) {
        child = this->elements[current].right;
    }

    if (current == this->root) {
        this->root = child;
    } else if (this->elements[parent].left == current) {
        this->elements[parent].left = child;
    } else {
        this->elements[parent].right = child;
    }

    this->freeNode(current);
    this->numElements--;

    return retVal;
}

int SortedMap::size() const {
    // BC: \Theta(1) | WC: \Theta(1) | OC: \Theta(1)
    return this->numElements;
}

bool SortedMap::isEmpty() const {
    // BC: \Theta(1) | WC: \Theta(1) | OC: \Theta(1)
    return this->numElements == 0;
}

SMIterator SortedMap::iterator() const {
    // BC: \Theta(1) | WC: \Theta(1) | OC: \Theta(1)
    return SMIterator(*this);
}

SortedMap::~SortedMap() {
    // BC: \Theta(1) | WC: \Theta(1) | OC: \Theta(1)
    delete[] this->elements;
}