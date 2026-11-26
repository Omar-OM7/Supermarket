#ifndef COMMON_H
#define COMMON_H

// Owner: Leader (#8)
// Shared structs used by ALL modules. Do NOT change without telling the team.

#include <string>
#include <iostream>
using namespace std;

struct Product {
    int    id;          // Product ID / Barcode (hash key)
    string name;
    double price;
    int    quantity;
};

struct Customer {
    int    id;
    string name;
    int    priority;    // higher = served first (VIP / express)
    long   timestamp;   // arrival time (tie-breaker: earlier first)
};

enum OperationType { ADD_ITEM, REMOVE_ITEM, CANCEL_ORDER };

struct Operation {
    OperationType type;
    int           customerId;
    Product       product;   // product affected by the operation
    int           qty;
};

#endif
