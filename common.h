#ifndef COMMON_H
#define COMMON_H

#include <string>
#include <iostream>
using namespace std;

struct Product {
    int    id;
    string name;
    double price;
    int    quantity;
};

struct Customer {
    int    id;
    string name;
    int    priority;
    long   timestamp;
};

enum OperationType { ADD_ITEM, REMOVE_ITEM, CANCEL_ORDER };

struct Operation {
    OperationType type;
    int           customerId;
    Product       product;
    int           qty;
};

#endif
