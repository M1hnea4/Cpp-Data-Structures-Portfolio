#include "Set.h"
#include "SetITerator.h"

// BC: Theta(1), AC: Theta(1), WC: Theta(1)
Set::Set() {
	this->capacity = 10;
	this->nrElements = 0;
	this->elements = new TElem[this->capacity];
}

// BC: Theta(1), AC: Theta(n), WC: Theta(n)
bool Set::add(TElem elem) {
	if (search(elem)) {
		return false;
	}
	if (this->nrElements == this->capacity) {
		this->capacity *= 2;
		TElem* newElements = new TElem[this->capacity];
		for (int i = 0; i < this->nrElements; i++) {
			newElements[i] = this->elements[i];
		}
		delete[] this->elements;
		this->elements = newElements;
	}

	this->elements[this->nrElements] = elem;
	this->nrElements++;
	return true;
}

// BC: Theta(1), AC: Theta(n), WC: Theta(n)
bool Set::remove(TElem elem) {
	for (int i = 0; i < this->nrElements; i++) {
		if (this->elements[i] == elem) {
			this->elements[i] = this->elements[this->nrElements - 1];
			this->nrElements--;
			return true;
		}
	}
	return false;
}

// BC: Theta(1), AC: Theta(n), WC: Theta(n)
bool Set::search(TElem elem) const {
	for (int i = 0; i < this->nrElements; i++) {
		if (this->elements[i] == elem) {
			return true;
		}
	}
	return false;
}

// BC: Theta(1), AC: Theta(1), WC: Theta(1)
int Set::size() const {
	return this->nrElements;
}

// BC: Theta(1), AC: Theta(1), WC: Theta(1)
bool Set::isEmpty() const {
	return this->nrElements == 0;
}

// BC: Theta(1), AC: Theta(1), WC: Theta(1)
Set::~Set() {
	delete[] this->elements;
}

// BC: Theta(1), AC: Theta(1), WC: Theta(1)
SetIterator Set::iterator() const {
	return SetIterator(*this);
}