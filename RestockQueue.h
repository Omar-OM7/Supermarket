#ifndef RESTOCKQUEUE_H
#define RESTOCKQUEUE_H

// Owner: Mohab Mahmoud Mohamed Ahmed
// Part I: Restocking System - Queue

#include "common.h"

struct RestockNode {
    Product info;
    RestockNode* link;
};

class RestockQueue {
private:
    RestockNode* queueFront;
    RestockNode* queueRear;
    int count;

public:
    RestockQueue() {
        queueFront = NULL;
        queueRear = NULL;
        count = 0;
    }

    ~RestockQueue() {
        RestockNode* temp;
        while (queueFront != NULL) {
            temp = queueFront;
            queueFront = queueFront->link;
            delete temp;
        }
        queueRear = NULL;
        count = 0;
    }

    RestockQueue(const RestockQueue&) = delete;
    RestockQueue& operator=(const RestockQueue&) = delete;

    bool isEmptyQueue() const {
        return (queueFront == NULL);
    }

    void addQueue(const Product& newProduct) {
        RestockNode* newNode = new RestockNode;
        newNode->info = newProduct;
        newNode->link = NULL;

        if (queueFront == NULL) {
            queueFront = newNode;
            queueRear = newNode;
        } else {
            queueRear->link = newNode;
            queueRear = queueRear->link;
        }
        count++;
        cout << "Added to restock queue: " << newProduct.name
             << " (ID: " << newProduct.id << ", Qty: " << newProduct.quantity << ")\n";
    }

    Product deleteQueue() {
        if (isEmptyQueue()) {
            cout << "Cannot remove from an empty restock queue.\n";
            return {-1, "", 0.0, 0};
        }

        RestockNode* temp = queueFront;
        Product restockedProduct = temp->info;

        queueFront = queueFront->link;
        delete temp;
        count--;

        if (queueFront == NULL) {
            queueRear = NULL;
        }

        cout << "Restocked and removed: " << restockedProduct.name
             << " (ID: " << restockedProduct.id << ")\n";
        return restockedProduct;
    }

    void checkQueueStatus() const {
        cout << "\n=== Restock Queue Status ===\n";
        if (isEmptyQueue()) {
            cout << "Queue is empty (0 products waiting).\n";
            cout << "============================\n";
            return;
        }

        cout << "Pending products: " << count << "\n";
        cout << "Next in line: " << queueFront->info.name
             << " (ID: " << queueFront->info.id << ")\n";

        RestockNode* current = queueFront;
        int i = 1;
        while (current != NULL) {
            cout << i << ". [ID: " << current->info.id << "] "
                 << current->info.name << " | Price: $" << current->info.price
                 << " | Needed Qty: " << current->info.quantity << "\n";
            current = current->link;
            i++;
        }
        cout << "============================\n";
    }
};

#endif
