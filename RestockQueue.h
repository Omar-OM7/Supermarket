#ifndef RESTOCKQUEUE_H
#define RESTOCKQUEUE_H

// Owner: Mohab Mahmoud Elshazly
// Part I: Restocking System - Queue

#include "common.h"

// Node structure holding a Product item from common.h
struct RestockNode {
    Product data;
    RestockNode* next;

    RestockNode(Product p) : data(p), next(nullptr) {}
};

class RestockQueue {
private:
    RestockNode* front; // Points to the oldest restock request (next to be processed)
    RestockNode* rear;  // Points to the most recently added restock request
    int count;          // Current number of pending restock requests

public:
    // Constructor: initializes an empty queue
    RestockQueue() : front(nullptr), rear(nullptr), count(0) {}

    // Destructor: deallocates all remaining nodes to prevent memory leaks
    ~RestockQueue() {
        while (!isEmpty()) {
            RestockNode* temp = front;
            front = front->next;
            delete temp;
        }
        rear = nullptr;
        count = 0;
    }

    // Prevent shallow copying to avoid double-free memory crashes
    RestockQueue(const RestockQueue&) = delete;
    RestockQueue& operator=(const RestockQueue&) = delete;

    // Checks if the restock queue is empty
    bool isEmpty() const {
        return front == nullptr;
    }

    // Returns the number of products waiting in the queue
    int size() const {
        return count;
    }

    // 1. Enqueue product for restock (accepts a Product struct)
    void enqueueProduct(Product p) {
        RestockNode* newNode = new RestockNode(p);

        if (isEmpty()) {
            front = rear = newNode;
        } else {
            rear->next = newNode;
            rear = newNode;
        }
        count++;
        cout << "[Enqueued] Product '" << p.name << "' (ID: " << p.id 
             << ", Restock Qty: " << p.quantity << ") added to restock queue.\n";
    }

    // Overloaded Enqueue: accepts individual product fields
    void enqueueProduct(int id, string name, int qtyNeeded, double price = 0.0) {
        Product p = {id, name, price, qtyNeeded};
        enqueueProduct(p);
    }

    // 2. Dequeue after restock (removes and returns the oldest product request)
    Product dequeueAfterRestock() {
        if (isEmpty()) {
            cout << "[Warning] Restock queue is empty. Nothing to dequeue.\n";
            return {-1, "", 0.0, 0}; // Sentinel Product indicating an empty queue
        }

        RestockNode* temp = front;
        Product restockedProduct = temp->data;

        front = front->next;
        if (front == nullptr) {
            rear = nullptr;
        }

        delete temp;
        count--;
        cout << "[Dequeued] Product '" << restockedProduct.name << "' (ID: " << restockedProduct.id 
             << ") restocked with Qty: " << restockedProduct.quantity << ".\n";
        return restockedProduct;
    }

    // 3. Check queue status (displays queue state and all waiting products)
    void checkQueueStatus() const {
        cout << "\n=== Restocking Queue Status ===\n";
        if (isEmpty()) {
            cout << "Status: EMPTY (0 products waiting for restock).\n";
            cout << "===============================\n";
            return;
        }

        cout << "Status: ACTIVE (" << count << " product(s) waiting)\n";
        cout << "Next in line -> ID: " << front->data.id 
             << " | Name: " << front->data.name 
             << " | Qty Needed: " << front->data.quantity << "\n";

        cout << "\nFull Waiting List:\n";
        RestockNode* current = front;
        int position = 1;
        while (current != nullptr) {
            cout << position++ << ". [ID: " << current->data.id << "] "
                 << current->data.name << " | Price: $" << current->data.price
                 << " | Needed Qty: " << current->data.quantity << "\n";
            current = current->next;
        }
        cout << "===============================\n";
    }
};

#endif
