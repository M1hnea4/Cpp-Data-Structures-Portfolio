#include "ListIterator.h"
#include "SortedIndexedList.h"
#include <iostream>
#include <exception>

using namespace std;

ListIterator::ListIterator(const SortedIndexedList& list) : list(list) {
	// BC: Θ(1)
	// WC: Θ(1)
	// OC: Θ(1)
	this->currentElement = list.head;
}

void ListIterator::first() {
	// BC: Θ(1)
	// WC: Θ(1)
	// OC: Θ(1)
	this->currentElement = list.head;
}

void ListIterator::next() {
	// BC: Θ(1)
	// WC: Θ(1)
	// OC: Θ(1)
	if (!this->valid()) {
		throw std::exception();
	}
	this->currentElement = list.next[this->currentElement];
}

bool ListIterator::valid() const {
	// BC: Θ(1)
	// WC: Θ(1)
	// OC: Θ(1)
	return this->currentElement != -1;
}

TComp ListIterator::getCurrent() const {
	// BC: Θ(1)
	// WC: Θ(1)
	// OC: Θ(1)
	if (!this->valid()) {
		throw std::exception();
	}
	return list.elements[this->currentElement];
}