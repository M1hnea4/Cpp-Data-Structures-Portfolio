#include "ListIterator.h"
#include "SortedIndexedList.h"
#include <iostream>
#include <exception>

using namespace std;

int SortedIndexedList::allocate() {
    // BC: Θ(1)
    // WC: Θ(n)
    // OC: O(n)
    if (this->firstEmpty == -1) {
        this->resize();
    }
    int newPos = this->firstEmpty;
    this->firstEmpty = this->next[this->firstEmpty];
    return newPos;
}

void SortedIndexedList::free(int pos) {
    // BC: Θ(1)
    // WC: Θ(1)
    // OC: Θ(1)
    this->next[pos] = this->firstEmpty;
    this->firstEmpty = pos;
}

void SortedIndexedList::resize() {
    // BC: Θ(n)
    // WC: Θ(n)
    // OC: Θ(n)
    int newCapacity = this->capacity * 2;
    TComp* newElements = new TComp[newCapacity];
    int* newNext = new int[newCapacity];

    for (int i = 0; i < this->capacity; i++) {
        newElements[i] = this->elements[i];
        newNext[i] = this->next[i];
    }

    for (int i = this->capacity; i < newCapacity - 1; i++) {
        newNext[i] = i + 1;
    }
    newNext[newCapacity - 1] = -1;

    this->firstEmpty = this->capacity;

    delete[] this->elements;
    delete[] this->next;

    this->elements = newElements;
    this->next = newNext;
    this->capacity = newCapacity;
}

SortedIndexedList::SortedIndexedList(Relation r) {
    // BC: Θ(n)
    // WC: Θ(n)
    // OC: Θ(n)
    this->capacity = 10;
    this->elements = new TComp[this->capacity];
    this->next = new int[this->capacity];
    this->head = -1;
    this->nrElements = 0;
    this->rel = r;

    for (int i = 0; i < this->capacity - 1; i++) {
        this->next[i] = i + 1;
    }
    this->next[this->capacity - 1] = -1;
    this->firstEmpty = 0;
}

int SortedIndexedList::size() const {
    // BC: Θ(1)
    // WC: Θ(1)
    // OC: Θ(1)
    return this->nrElements;
}

bool SortedIndexedList::isEmpty() const {
    // BC: Θ(1)
    // WC: Θ(1)
    // OC: Θ(1)
    return this->nrElements == 0;
}

TComp SortedIndexedList::getElement(int i) const {
    // BC: Θ(1)
    // WC: Θ(n)
    // OC: O(n)
    if (i < 0 || i >= this->nrElements) {
        throw std::exception();
    }

    int current = this->head;
    int currentLogicalPos = 0;

    while (current != -1 && currentLogicalPos < i) {
        current = this->next[current];
        currentLogicalPos++;
    }

    return this->elements[current];
}

TComp SortedIndexedList::remove(int i) {
    // BC: Θ(1)
    // WC: Θ(n)
    // OC: O(n)
    if (i < 0 || i >= this->nrElements) {
        throw std::exception();
    }

    int current = this->head;
    int prev = -1;
    int currentLogicalPos = 0;

    while (current != -1 && currentLogicalPos < i) {
        prev = current;
        current = this->next[current];
        currentLogicalPos++;
    }

    if (prev == -1) {
        this->head = this->next[this->head];
    } else {
        this->next[prev] = this->next[current];
    }

    TComp deletedValue = this->elements[current];

    this->free(current);
    this->nrElements--;

    return deletedValue;
}

int SortedIndexedList::search(TComp e) const {
    // BC: Θ(1)
    // WC: Θ(n)
    // OC: O(n)
    int current = this->head;
    int logicalPos = 0;

    while (current != -1) {
        if (this->elements[current] == e) {
            return logicalPos;
        }
        current = this->next[current];
        logicalPos++;
    }

    return -1;
}

void SortedIndexedList::add(TComp e) {
    // BC: Θ(1)
    // WC: Θ(n)
    // OC: O(n)
    int newIndex = this->allocate();
    this->elements[newIndex] = e;
    this->next[newIndex] = -1;
    if (this->head == -1) {
        this->head = newIndex;
    } else {
        int current = this->head;
        int prev = -1;
        while (current != -1 && this->rel(this->elements[current], e)) {
            prev = current;
            current = this->next[current];
        }
        if (prev == -1) {
            this->next[newIndex] = this->head;
            this->head = newIndex;
        } else {
            this->next[newIndex] = current;
            this->next[prev] = newIndex;
        }
    }

    this->nrElements++;
}

ListIterator SortedIndexedList::iterator() {
    // BC: Θ(1)
    // WC: Θ(1)
    // OC: Θ(1)
    return ListIterator(*this);
}

SortedIndexedList::~SortedIndexedList() {
    // BC: Θ(1)
    // WC: Θ(1)
    // OC: Θ(1)
    delete[] this->elements;
    delete[] this->next;
}