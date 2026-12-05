#ifndef STACK_H
#define STACK_H

// Owner: Member #4
// Part D: Undo operations - Stack (push, pop, peek)

#include "common.h"
#include <vector>
class Stack {
private:
    vector<Operation> data;
    static string typeName(OperationType type) {
        if (type == ADD_ITEM) return "ADD_ITEM";
        if (type == REMOVE_ITEM) return "REMOVE_ITEM";
        return "CANCEL_ORDER";
    }
public:
    bool isEmpty() const {
        return data.empty();
    }
    int size() const {
       // return data.size();
        return static_cast<int>(data.size());
    }

    // Add operation
   bool push(const Operation& operation) {
    data.push_back(operation);
    return true;
    }   

    // Remove last operation
    bool pop(Operation& removed) {
        if (isEmpty()) return false;

        removed = data.back();
        data.pop_back();

        return true;
    }

    // View last operation without removing it
    bool peek(Operation& last) const {
        if (isEmpty()) return false;
        last = data.back();
        return true;
    }

    // Display operations, newest first
    void display() const {
        cout << string(60, '=') << "\n";
        cout << "UNDO HISTORY (" << size()
             << " cart action(s), newest first)\n";
        cout << string(60, '=') << "\n";

        if (isEmpty()) {
            cout << "No cart actions recorded yet.\n";
        }
        else {
            int number = 1;
            for (int i = static_cast<int>(data.size()) - 1; i >= 0; i--) {
                const Operation& op = data[i];
                cout << number << ". " << typeName(op.type) << " | customer " << op.customerId;

                if (op.type == CANCEL_ORDER) {
                    cout << " | order with " << op.qty << " unit(s)";
                }
                else {
                    cout << " | " << op.product.name << " x " << op.qty;
                }

                cout << "\n";
                number++;
            }
        }

        cout << string(62, '=') << "\n";
    }

    // Remove all operations
    void clear() {
        data.clear();
    }
};

#endif
