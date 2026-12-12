
#include "HashTable.h"

HashTable::HashTable() {
    for (int i = 0; i < SIZE; i++)
        status[i] = 0;
}

int HashTable::hashFunction(int id) {
    return id % SIZE;
}

void HashTable::insert(Product p) {
    int index = hashFunction(p.id);

    for (int i = 0; i < SIZE; i++) {
        int pos = (index + i) % SIZE;

        if (status[pos] == 1 && table[pos].id == p.id) {
            table[pos] = p;
            return;
        }

        if (status[pos] == 0 || status[pos] == 2) {
            table[pos] = p;
            status[pos] = 1;
            return;
        }
    }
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
