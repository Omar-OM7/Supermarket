#ifndef RESTOCKQUEUE_H
#define RESTOCKQUEUE_H

// Owner: Mohab Mahmoud Elshazly
// Part I: Restocking System - Queue

#include "common.h"
#include <iostream>
#include <string>
using namespace std;

// هيكل بيانات المنتج المطلوب إعادة تخزينه
struct RestockItem {
    int productID;
    string productName;
    int quantityToRestock;
};

// عقدة الطابور (Node)
struct RestockNode {
    RestockItem data;
    RestockNode* next;

    RestockNode(RestockItem item) : data(item), next(nullptr) {}
};

class RestockQueue {
private:
    RestockNode* front; // أول منتج دخل الطابور (عليه الدور)
    RestockNode* rear;  // آخر منتج دخل الطابور
    int count;          // عدد المنتجات المنتظرة حالياً

public:
    RestockQueue() : front(nullptr), rear(nullptr), count(0) {}

    ~RestockQueue() {
        while (!isEmpty()) {
            dequeueAfterRestock();
        }
    }

    bool isEmpty() const {
        return front == nullptr;
    }

    // 1. Enqueue product for restock
    void enqueueProduct(int id, string name, int qty) {
        RestockItem newItem = {id, name, qty};
        RestockNode* newNode = new RestockNode(newItem);

        if (isEmpty()) {
            front = rear = newNode;
        } else {
            rear->next = newNode;
            rear = newNode;
        }
        count++;
        cout << "[Enqueued] Product '" << name << "' (ID: " << id 
             << ", Qty: " << qty << ") added to restock queue.\n";
    }

    // 2. Dequeue after restock
    RestockItem dequeueAfterRestock() {
        if (isEmpty()) {
            cout << "[Warning] Restock queue is empty. Nothing to dequeue.\n";
            return {-1, "", 0};
        }

        RestockNode* temp = front;
        RestockItem item = temp->data;

        front = front->next;
        if (front == nullptr) {
            rear = nullptr;
        }

        delete temp;
        count--;
        cout << "[Dequeued] Product '" << item.productName << "' (ID: " << item.productID 
             << ") has been restocked with Qty: " << item.quantityToRestock << ".\n";
        return item;
    }

    // 3. Check queue status
    void checkQueueStatus() const {
        cout << "\n=== Restocking Queue Status ===\n";
        if (isEmpty()) {
            cout << "Status: EMPTY (0 products waiting for restock).\n";
            cout << "===============================\n";
            return;
        }

        cout << "Status: ACTIVE (" << count << " product(s) waiting)\n";
        cout << "Next in line -> ID: " << front->data.productID 
             << " | Name: " << front->data.productName 
             << " | Qty: " << front->data.quantityToRestock << "\n";
        
        cout << "\nFull Waiting List:\n";
        RestockNode* current = front;
        int position = 1;
        while (current != nullptr) {
            cout << position++ << ". [ID: " << current->data.productID << "] "
                 << current->data.productName << " (Needed: " 
                 << current->data.quantityToRestock << ")\n";
            current = current->next;
        }
        cout << "===============================\n";
    }
};

#endif
