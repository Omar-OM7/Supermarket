
#ifndef HASHTABLE_H
#define HASHTABLE_H

#include "common.h"

class HashTable {
private:
    static const int SIZE = 100;
    Product table[SIZE];
    int status[SIZE]; // 0 = Empty, 1 = Full, 2 = Deleted

    int hashFunction(int id);

public:
    HashTable();

    void insert(Product p);
    bool update(int id, double newPrice, int newQuantity);
    Product* search(int id);
    void remove(int id);
    const Product* getAt(int index) const;
    int capacity() const { return SIZE; }
};

#endif
