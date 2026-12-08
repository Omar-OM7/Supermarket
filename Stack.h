#ifndef STACK_H
#define STACK_H

// Owner: Member Rawan
// Part D: Undo operations - Stack (push, pop, peek)

#include "common.h"

class Stack {
private:
    Operation* data;
    int capacity;
    int topIndex;
    static string typeName(OperationType type) {
        if (type == ADD_ITEM) return "ADD_ITEM";
        if (type == REMOVE_ITEM) return "REMOVE_ITEM";
        return "CANCEL_ORDER";
    }
    void resize() {
        int newCapacity = capacity * 2;

        Operation* newData = new Operation[newCapacity];

        for (int i = 0; i <= topIndex; i++) {
            newData[i] = data[i];
        }
        delete[] data;

        data = newData;
        capacity = newCapacity;
    }

public:
    Stack() {
        capacity = 10;
        topIndex = -1;
        data = new Operation[capacity];
    }

    ~Stack() {
        delete[] data;
    }

    bool isEmpty() const {
        return topIndex == -1;
    }

    int size() const {
        return topIndex + 1;
    }

    bool push(const Operation& operation) {
        if (topIndex == capacity - 1) {
            resize();
        }
        topIndex++;
        data[topIndex] = operation;
        return true;
    }

    bool pop(Operation& removed) {
        if (isEmpty()) return false;
        removed = data[topIndex];
        topIndex--;
        return true;
    }

    bool peek(Operation& last) const {

        if (isEmpty()) return false;

        last = data[topIndex];

        return true;
    }

  
    void display() const {

        cout << string(60, '=') << "\n";
        cout << "UNDO HISTORY (" << size() << " cart action(s), newest first)\n";
        cout << string(60, '=') << "\n";
        if (isEmpty()) {
            cout << "No cart actions recorded yet.\n";
        }
        else {
            int number = 1;
            for (int i = topIndex; i >= 0; i--) {
                const Operation& op = data[i];
                cout << number << ". "<< typeName(op.type)<< " | customer " << op.customerId;
                if (op.type == CANCEL_ORDER) {
                    cout << " | order with " << op.qty << " unit(s)";
                }
                else {
                    cout << " | "<< op.product.name<< " x " << op.qty;
                }
                cout << "\n";
                number++;
            }
        }

        cout << string(60, '=') << "\n";
    }

    void clear() {
        topIndex = -1;
    }
};

#endif
