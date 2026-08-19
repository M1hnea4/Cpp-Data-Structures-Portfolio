#include "SMIterator.h"
#include "SortedMap.h"
#include <exception>

using namespace std;

SMIterator::SMIterator(const SortedMap& m) : map(m){
	// BC: \Theta(1) | WC: \Theta(numElements) | OC: O(log(numElements))
	this->first();
}

void SMIterator::first(){
	// BC: \Theta(1) | WC: \Theta(numElements) | OC: O(log(numElements))
	this->stack.clear();
	int current = map.root;
	while (current != -1) {
		this->stack.push_back(current);
		current = map.elements[current].left;
	}
	if (!this->stack.empty()) {
		this->currentNode = this->stack.back();
	} else {
		this->currentNode = -1;
	}
}

void SMIterator::next(){
	// BC: \Theta(1) | WC: \Theta(numElements) | OC: \Theta(1) amortizat
	if (!this->valid()) {
		throw std::exception();
	}

	int node = this->stack.back();
	this->stack.pop_back();

	if (map.elements[node].right != -1) {
		int rightChild = map.elements[node].right;
		while (rightChild != -1) {
			this->stack.push_back(rightChild);
			rightChild = map.elements[rightChild].left;
		}
	}

	if (!this->stack.empty()) {
		this->currentNode = this->stack.back();
	} else {
		this->currentNode = -1;
	}
}

bool SMIterator::valid() const{
	// BC: \Theta(1) | WC: \Theta(1) | OC: \Theta(1)
	return this->currentNode != -1;
}

TElem SMIterator::getCurrent() const{
	// BC: \Theta(1) | WC: \Theta(1) | OC: \Theta(1)
	if (!this->valid()) {
		throw std::exception();
	}
	return map.elements[this->currentNode].info;
}