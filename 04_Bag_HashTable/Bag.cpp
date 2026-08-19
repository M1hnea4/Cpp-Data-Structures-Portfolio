#include "Bag.h"
#include "BagIterator.h"
#include <exception>
#include <iostream>
#include <cmath>

using namespace std;

int Bag::hash(TElem e) const {
    // BC: Theta(1) | WC: Theta(1) | OC: Theta(1)
    return abs(e) % this->capacity;
}

void Bag::changeFirstEmpty() {
    // BC: Theta(1) | WC: Theta(capacity) | OC: O(capacity)
    while (this->firstEmpty >= 0 && (this->table[this->firstEmpty].frequency != 0 || this->table[this->firstEmpty].next != -1)) {
        this->firstEmpty--;
    }
}

void Bag::resizeAndRehash() {
    // BC: Theta(capacity) | WC: Theta(capacity^2) | OC: O(capacity) average
    int oldCapacity = this->capacity;
    Node* oldTable = this->table;

    this->capacity *= 2;
    this->table = new Node[this->capacity];
    for (int i = 0; i < this->capacity; i++) {
        this->table[i].frequency = 0;
        this->table[i].next = -1;
    }
    this->firstEmpty = this->capacity - 1;

    for (int i = 0; i < oldCapacity; i++) {
        if (oldTable[i].frequency > 0) {
            TElem elem = oldTable[i].element;
            int freq = oldTable[i].frequency;

            int pos = this->hash(elem);

            if (this->table[pos].frequency == 0 && this->table[pos].next == -1) {
                this->table[pos].element = elem;
                this->table[pos].frequency = freq;
                if (pos == this->firstEmpty) {
                    this->changeFirstEmpty();
                }
            } else {
                int current = pos;
                while (this->table[current].next != -1) {
                    current = this->table[current].next;
                }

                this->changeFirstEmpty();
                int newPos = this->firstEmpty;

                this->table[newPos].element = elem;
                this->table[newPos].frequency = freq;
                this->table[newPos].next = -1;

                this->table[current].next = newPos;
            }
        }
    }
    delete[] oldTable;
}

Bag::Bag() {
    // BC: Theta(capacity) | WC: Theta(capacity) | OC: Theta(capacity)
    this->capacity = 16;
    this->table = new Node[this->capacity];
    for (int i = 0; i < this->capacity; i++) {
        this->table[i].frequency = 0;
        this->table[i].next = -1;
    }
    this->firstEmpty = this->capacity - 1;
    this->totalElements = 0;
}

void Bag::add(TElem elem) {
    // BC: Theta(1) | WC: Theta(capacity) | OC: O(1) amortized
    int pos = this->hash(elem);

    if (this->table[pos].frequency == 0 && this->table[pos].next == -1) {
        this->table[pos].element = elem;
        this->table[pos].frequency = 1;
        this->totalElements++;
        if (pos == this->firstEmpty) {
            this->changeFirstEmpty();
        }
        return;
    }

    int current = pos;
    int prev = -1;
    while (current != -1) {
        if (this->table[current].element == elem && this->table[current].frequency > 0) {
            this->table[current].frequency++;
            this->totalElements++;
            return;
        }
        prev = current;
        current = this->table[current].next;
    }

    this->changeFirstEmpty();
    if (this->firstEmpty == -1) {
        this->resizeAndRehash();
        this->add(elem);
        return;
    }

    int newPos = this->firstEmpty;
    this->table[newPos].element = elem;
    this->table[newPos].frequency = 1;
    this->table[newPos].next = -1;

    this->table[prev].next = newPos;
    this->totalElements++;

    this->changeFirstEmpty();
}

bool Bag::remove(TElem elem) {
    // BC: Theta(1) | WC: Theta(capacity) | OC: O(1) average
    int pos = this->hash(elem);
    int current = pos;

    while (current != -1) {
        if (this->table[current].element == elem && this->table[current].frequency > 0) {
            this->table[current].frequency--;
            this->totalElements--;
            return true;
        }
        current = this->table[current].next;
    }

    return false;
}

bool Bag::search(TElem elem) const {
    // BC: Theta(1) | WC: Theta(capacity) | OC: O(1) average
    int pos = this->hash(elem);
    int current = pos;

    while (current != -1) {
        if (this->table[current].element == elem && this->table[current].frequency > 0) {
            return true;
        }
        current = this->table[current].next;
    }
    return false;
}

int Bag::nrOccurrences(TElem elem) const {
    // BC: Theta(1) | WC: Theta(capacity) | OC: O(1) average
    int pos = this->hash(elem);
    int current = pos;

    while (current != -1) {
        if (this->table[current].element == elem && this->table[current].frequency > 0) {
            return this->table[current].frequency;
        }
        current = this->table[current].next;
    }
    return 0;
}

int Bag::size() const {
    // BC: Theta(1) | WC: Theta(1) | OC: Theta(1)
    return this->totalElements;
}

bool Bag::isEmpty() const {
    // BC: Theta(1) | WC: Theta(1) | OC: Theta(1)
    return this->totalElements == 0;
}

BagIterator Bag::iterator() const {
    // BC: Theta(1) | WC: Theta(1) | OC: Theta(1)
    return BagIterator(*this);
}

Bag::~Bag() {
    // BC: Theta(1) | WC: Theta(1) | OC: Theta(1)
    delete[] this->table;
}