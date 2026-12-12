
#include "HashTable.h"

HashTable::HashTable() {
    for (int i = 0; i < SIZE; i++)
        status[i] = 0;
}

int HashTable::hashFunction(int id) {
    return id % SIZE;
}

void HashTable::insert(Product p) {
    Product* existing = search(p.id);
    if (existing != nullptr) {
        *existing = p;
        return;
    }

    int index = hashFunction(p.id);

    for (int i = 0; i < SIZE; i++) {
        int pos = (index + i) % SIZE;

        if (status[pos] != 1) {
            table[pos] = p;
            status[pos] = 1;
            return;
        }
    }
}

bool HashTable::update(int id, double newPrice, int newQuantity) {
    Product* product = search(id);
    if (product == nullptr)
        return false;

    product->price = newPrice;
    product->quantity = newQuantity;
    return true;
}

const Product* HashTable::getAt(int index) const {
    if (index < 0 || index >= SIZE || status[index] != 1)
        return nullptr;

    return &table[index];
}

Product* HashTable::search(int id) {
    int index = hashFunction(id);

    for (int i = 0; i < SIZE; i++) {
        int pos = (index + i) % SIZE;

        if (status[pos] == 0)
            return nullptr;

        if (status[pos] == 1 && table[pos].id == id)
            return &table[pos];
    }

    return nullptr;
}

void HashTable::remove(int id) {
    int index = hashFunction(id);

    for (int i = 0; i < SIZE; i++) {
        int pos = (index + i) % SIZE;

        if (status[pos] == 0)
            return;

        if (status[pos] == 1 && table[pos].id == id) {
            status[pos] = 2;
            return;
        }
    }
}
