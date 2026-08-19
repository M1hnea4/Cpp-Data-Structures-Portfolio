#include "SetIterator.h"
#include "Set.h"
#include <exception>

// BC: Theta(1), AC: Theta(1), WC: Theta(1)
SetIterator::SetIterator(const Set& m) : set(m)
{
	this->current = 0;
}

// BC: Theta(1), AC: Theta(1), WC: Theta(1)
void SetIterator::first() {
	this->current = 0;
}

// BC: Theta(1), AC: Theta(1), WC: Theta(1)
void SetIterator::next() {
	if (!valid()) {
		throw std::exception();
	}
	this->current++;
}

// BC: Theta(1), AC: Theta(1), WC: Theta(1)
TElem SetIterator::getCurrent()
{
	if (!valid()) {
		throw std::exception();
	}
	return set.elements[this->current];
}

// BC: Theta(1), AC: Theta(1), WC: Theta(1)
bool SetIterator::valid() const {
	return this->current < set.nrElements;
}