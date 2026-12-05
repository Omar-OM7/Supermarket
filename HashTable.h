#ifndef HASHTABLE_H
#define HASHTABLE_H

// Owner: Member #1
// Part A: Product lookup - Hash Table (insert / search / delete / update)

#include "common.h"
#include <vector>

class HashTable {
private:
    struct HashNode {
        Product data;
        HashNode* next;

        explicit HashNode(const Product& p) : data(p), next(nullptr) {}
    };

    static constexpr double MAX_LOAD_FACTOR = 0.75;

    HashNode** buckets;
    int capacity;
    int count;

    static bool isPrime(int n);
    static int nextPrime(int n);

    int hashFunction(int id) const;
    HashNode* findNode(int id) const;
    void rehash(int newCapacity);
    void copyFrom(const HashTable& other);

public:
    explicit HashTable(int initialCapacity = 101);
    ~HashTable();
    HashTable(const HashTable& other);
    HashTable& operator=(const HashTable& other);

    // Core operations required by Part A
    bool insert(const Product& product);
    Product* search(int id);
    const Product* search(int id) const;
    bool remove(int id);

    // Update product price and/or quantity
    bool updatePrice(int id, double newPrice);
    bool updateQuantity(int id, int newQuantity);
    bool update(int id, double newPrice, int newQuantity);
    bool adjustQuantity(int id, int delta);

    // Utility and inspection helpers
    bool contains(int id) const;
    bool isEmpty() const;
    int size() const;
    int getCapacity() const;
    double getLoadFactor() const;
    vector<Product> getAllProducts() const;
    void clear();
    void display() const;
};

#endif
