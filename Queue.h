#ifndef QUEUE_H
#define QUEUE_H

// Owner: Malak Ahmed Mohamed
// Part B: Customer service line

#include "common.h"

class CustomerQueue {
private:
    static const int maxQueueSize = 20;
    int count;
    int queueFront;
    int queueRear;
    Customer list[maxQueueSize];

public:
    CustomerQueue() {
        queueFront = 0;
        queueRear = maxQueueSize - 1;
        count = 0;
    }



    bool isEmpty() const {
        return (count == 0);
    }


    bool isFull() const {
        return (count == maxQueueSize);
    }


    int queue_Size() const {
        return count;
    }


    Customer front() const {
        if (isEmpty()) {
            cout << "Customer line is empty." << endl;
            return Customer{-1, "N/A", -1, -1};
        }
        return list[queueFront];
    }


    Customer back() const {
        if (isEmpty()) {
            cout << "Customer line is empty." << endl;
            return Customer{-1, "N/A", -1, -1};
        }
        return list[queueRear];
    }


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


    bool dequeue_And_Return_Dequeued_Customer(Customer& servedCustomer) {
        if (isEmpty()) {
            cout << "Customer line is empty. No customer to serve." << endl;
            servedCustomer = {-1, "N/A", -1, -1};
            return false;
        }

        servedCustomer = list[queueFront];
        return dequeue();
    }



    int get_Position_Of_Any_Customer(int customerId) const {
        int n = queueFront;
        for (int i = 0; i < count; i++) {
            if (list[n].id == customerId) {
                return i + 1;
            }
            n = (n + 1) % maxQueueSize;
        }
        return -1;
    }



    void display_All_Customers() const {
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
