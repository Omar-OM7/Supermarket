#ifndef QUEUE_H
#define QUEUE_H

// Owner: Malak Ahmed Mohamed
// Part B: Customer service line

#include "common.h"

class CustomerQueue {
private:
    static const int maxQueueSize = 20; //maximum number of customers allowed in one cashier line
    int count;
    int queueFront;
    int queueRear;
    Customer list[maxQueueSize];

public:
    // Constructor
    CustomerQueue() {
        queueFront = 0;
        queueRear = maxQueueSize - 1;
        count = 0;
    }


    // Check if cashier is empty
    bool isEmpty() const {
        return (count == 0);
    }

    // Check if the customer line has reached maximum capacity
    bool isFull() const {
        return (count == maxQueueSize);
    }

    // Return the number of customers currently waiting in line
    int size() const {
        return count;
    }

    // Return pointer to the next customer to be served (nullptr if empty)
    Customer* front() {
        if (isEmpty()) {
            cout << "Customer line is empty." << endl;
            return nullptr;
        }
        return &list[queueFront];
    }

    // Return pointer to the last customer in line (nullptr if empty)
    Customer* back() {
        if (isEmpty()) {
            cout << "Customer line is empty." << endl;
            return nullptr;
        }
        return &list[queueRear];
    }

    // Customer joins the line (returns true on success, false if full)
    bool enqueue(const Customer& customer) {
        if (!isFull()) {
            queueRear = (queueRear + 1) % maxQueueSize;
            count++;
            list[queueRear] = customer;
            cout << customer.name << " joined the line. (Position #" << count << ")" << endl;
            return true;
        }
        cout << "Customer line is full. Can't add " << customer.name << "." << endl;
        return false;
    }

    // Remove the customer at the front only (returns true on success, false if empty)
    bool dequeue() {
        if (!isEmpty()) {
            cout << "Now serving: " << list[queueFront].name
                    << " (ID: " << list[queueFront].id << ")" << endl;
            count--;
            cout << "Waiting Line: " << count << endl;
            queueFront = (queueFront + 1) % maxQueueSize;
            return true;
        }
        cout << "Customer line is empty. No customer to serve." << endl;
        return false;
    }

    // Remove the front customer and return their data (returns false if empty)
    bool serveCustomer(Customer& servedCustomer) {
        if (!isEmpty()) {
            servedCustomer = list[queueFront];
        }
        return dequeue();
    }


    // Look up a customer by ID and return their position
    int getPosition(int customerId) const {
        int n = queueFront;
        for (int i = 0; i < count; i++) {
            if (list[n].id == customerId) {
                return i + 1;
            }
            n = (n + 1) % maxQueueSize;
        }
        return -1;
    }


    // Display all customers currently waiting in the line
    void display() const {
        if (isEmpty()) {
            cout << "Customer line is empty." << endl;
            return;
        }
        cout << "========================================" << endl;
        cout << " Customer Service Line (" << count << " waiting)" << endl;
        cout << "========================================" << endl;
        int n = queueFront;
        for (int i = 0; i < count; i++) {
            cout << "  #" << (i + 1)
                    << " | ID: " << list[n].id
                    << " | Name: " << list[n].name
                    << " | Arrival: " << list[n].timestamp;
            if (i == 0) cout << "  -> NEXT TO BE SERVED";
            cout << endl;
            n = (n + 1) % maxQueueSize;
        }
        cout << "========================================" << endl;
    }
};

#endif
