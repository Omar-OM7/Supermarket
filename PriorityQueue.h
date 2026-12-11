#ifndef PRIORITYQUEUE_H
#define PRIORITYQUEUE_H

// Owner: Member #3
// Part C: Express & VIP lane - Priority Queue / Heap

#include "common.h"

using namespace std;

class PriorityQueue
{
private:
    Customer *list;
    int length;
    int maxSize;

    bool isHigher(Customer a, Customer b)
    {
        if (a.priority != b.priority)
            return a.priority > b.priority;
        return a.timestamp < b.timestamp;
    }

    void moveUp(int i)
    {

        while (i > 0 && isHigher(list[i], list[(i - 1) / 2]))
        {
            int parent = (i - 1) / 2;
            Customer temp = list[i];
            list[i] = list[parent];
            list[parent] = temp;
            i = parent;
        }
    }

    void moveDown(int i)
    {
        while (true)
        {
            int left = 2 * i + 1;
            int right = 2 * i + 2;
            int best = i;

            if (left < length && isHigher(list[left], list[best]))
                best = left;
            if (right < length && isHigher(list[right], list[best]))
                best = right;

            if (best == i)
                break;

            Customer temp = list[i];
            list[i] = list[best];
            list[best] = temp;
            i = best;
        }
    }

public:
    PriorityQueue(int size = 100)
    {
        length = 0;
        maxSize = size;
        list = new Customer[maxSize];
    }

    bool isEmpty()
    {
        return length == 0;
    }

    bool isFull()
    {
        return length == maxSize;
    }

    void insertCustomer(Customer c)
    {
        if (isFull())
        {
            cout << "Queue is full" << endl;
            return;
        }
        list[length] = c;
        int i = length;
        length++;
        moveUp(i);
    }

    Customer peek()
    {
        if (isEmpty())
        {
            cout << "Queue is empty" << endl;
            Customer empty = {-1, "", -1, -1};
            return empty;
        }
        return list[0];
    }

    Customer extractTop()
    {
        if (isEmpty())
        {
            cout << "Queue is empty" << endl;
            Customer empty = {-1, "", -1, -1};
            return empty;
        }

        Customer top = list[0];
        list[0] = list[length - 1];
        length--;
        moveDown(0);
        return top;
    }

    bool updatePriority(int customerId, int newPriority)
    {
        for (int i = 0; i < length; i++)
        {
            if (list[i].id == customerId)
            {
                int oldPriority = list[i].priority;
                list[i].priority = newPriority;

                if (newPriority > oldPriority)
                    moveUp(i);
                else
                    moveDown(i);
                return true;
            }
        }
        cout << "Customer not found" << endl;
        return false;
    }

    ~PriorityQueue()
    {
        delete[] list;
    }
};

#endif