#include "MultiMapIterator.h"
#include "MultiMap.h"
#include <exception>

MultiMapIterator::MultiMapIterator(const MultiMap& c): col(c) {
	/* BC: Theta(1) WC: Theta(1) OC: Theta(1) */
	this->first();
}

TElem MultiMapIterator::getCurrent() const {
	/* BC: Theta(1) WC: Theta(1) OC: Theta(1) */
	if (!this->valid()) {
		throw std::exception();
	}
	return {currentKey->key, currentValue->value};
}

bool MultiMapIterator::valid() const {
	/* BC: Theta(1) WC: Theta(1) OC: Theta(1) */
	return (this->currentKey != nullptr && this->currentValue != nullptr);
}

void MultiMapIterator::next() {
	/* BC: Theta(1) WC: O(K) OC: O(K) */
	if (!this->valid()) {
		throw std::exception();
	}

	this->currentValue = this->currentValue->next;

	if (this->currentValue == nullptr) {
		this->currentKey = this->currentKey->next;

		while (this->currentKey != nullptr && this->currentKey->valuesHead == nullptr) {
			this->currentKey = this->currentKey->next;
		}

		if (this->currentKey != nullptr) {
			this->currentValue = this->currentKey->valuesHead;
		}
	}
}

void MultiMapIterator::first() {
	/* BC: Theta(1) WC: Theta(1) OC: Theta(1) */
	this->currentKey = col.head;
	if (this->currentKey != nullptr) {
		this->currentValue = this->currentKey->valuesHead;
	} else {
		this->currentValue = nullptr;
	}
}