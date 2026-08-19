#include "MultiMap.h"
#include "MultiMapIterator.h"
#include <exception>
#include <iostream>
#include <vector>

using namespace std;

MultiMap::MultiMap() {
    /* BC: Theta(1) WC: Theta(1) OC: Theta(1) */
    this->head = nullptr;
    this->count = 0;
}

void MultiMap::add(TKey c, TValue v) {
    /* BC: Theta(1) WC: Theta(K) OC: O(K) , K - nr. of keys*/
    KeyNode* currK = head;
    while (currK != nullptr && currK->key != c) {
       currK = currK->next;
    }

    if (currK == nullptr) {
       KeyNode* newK = new KeyNode;
       newK->key = c;
       newK->next = head;
       head = newK;

       ValueNode* newV = new ValueNode;
       newV->value = v;
       newV->next = nullptr;
       newK->valuesHead = newV;
    } else {
       ValueNode* newV = new ValueNode;
       newV->value = v;
       newV->next = currK->valuesHead;
       currK->valuesHead = newV;
    }
    this->count++;
}

bool MultiMap::remove(TKey c, TValue v) {
    /* BC: Theta(1) WC: Theta(K + Vk) OC: O(K + Vk) ,Vk - nr of values as. to a key*/
    KeyNode* currK = head;
    while (currK != nullptr && currK->key != c) {
       currK = currK->next;
    }

    if (currK == nullptr) return false;

    ValueNode* currV = currK->valuesHead;
    ValueNode* prevV = nullptr;

    while (currV != nullptr && currV->value != v) {
       prevV = currV;
       currV = currV->next;
    }

    if (currV == nullptr) return false;

    if (prevV == nullptr) {
       currK->valuesHead = currV->next;
    } else {
       prevV->next = currV->next;
    }

    delete currV;
    this->count--;
    return true;
}

vector<TValue> MultiMap::search(TKey c) const {
    /* BC: Theta(1) WC: Theta(K + Vk) OC: O(K + Vk) */
    vector<TValue> results;
    KeyNode* currK = head;
    while (currK != nullptr && currK->key != c) {
       currK = currK->next;
    }

    if (currK != nullptr) {
       ValueNode* currV = currK->valuesHead;
       while (currV != nullptr) {
          results.push_back(currV->value);
          currV = currV->next;
       }
    }
    return results;
}

int MultiMap::size() const {
    /* BC: Theta(1) WC: Theta(1) OC: Theta(1) */
    return this->count;
}

bool MultiMap::isEmpty() const {
    /* BC: Theta(1) WC: Theta(1) OC: Theta(1) */
    return this->count == 0;
}

MultiMapIterator MultiMap::iterator() const {
    /* BC: Theta(1) WC: Theta(1) OC: Theta(1) */
    return MultiMapIterator(*this);
}

MultiMap::~MultiMap() {
    /* BC: Theta(1) WC: Theta(N + K) OC: Theta(N + K), N- number of pairs (key,node) */
    while (head != nullptr) {
       ValueNode* vCurr = head->valuesHead;
       while (vCurr != nullptr) {
          ValueNode* vNext = vCurr->next;
          delete vCurr;
          vCurr = vNext;
       }
       KeyNode* kNext = head->next;
       delete head;
       head = kNext;
    }
}