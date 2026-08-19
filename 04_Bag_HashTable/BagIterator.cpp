#include <exception>
#include "BagIterator.h"
#include "Bag.h"

using namespace std;

BagIterator::BagIterator(const Bag& c): bag(c) {
    // BC: Theta(1)
    // WC: Theta(capacity)
    // OC: O(capacity)
    this->currentIndex = 0;
    this->currentFreq = 1;
    while (this->currentIndex < bag.capacity && bag.table[this->currentIndex].frequency == 0) {
       this->currentIndex++;
    }
}

void BagIterator::first() {
    // BC: Theta(1)
    // WC: Theta(capacity)
    // OC: O(capacity)
    this->currentIndex = 0;
    this->currentFreq = 1;
    while (this->currentIndex < bag.capacity && bag.table[this->currentIndex].frequency == 0) {
       this->currentIndex++;
    }
}

void BagIterator::next() {
    // BC: Theta(1)
    // WC: Theta(capacity)
    // OC: Theta(1)
    if (!this->valid()) {
       throw std::exception();
    }

    if (this->currentFreq < bag.table[this->currentIndex].frequency) {
       this->currentFreq++;
    } else {
       this->currentIndex++;
       this->currentFreq = 1;
       while (this->currentIndex < bag.capacity && bag.table[this->currentIndex].frequency == 0) {
          this->currentIndex++;
       }
    }
}

bool BagIterator::valid() const {
    // BC: Theta(1)
    // WC: Theta(1)
    // OC: Theta(1)
    return this->currentIndex < bag.capacity;
}

TElem BagIterator::getCurrent() const {
    // BC: Theta(1)
    // WC: Theta(1)
    // OC: Theta(1)
    if (!this->valid()) {
       throw std::exception();
    }
    return bag.table[this->currentIndex].element;
}