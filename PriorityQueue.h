#ifndef PRIORITYQUEUE_H
#define PRIORITYQUEUE_H

// Owner: Member #3
// Part C: Express & VIP lane - Priority Queue / Heap

#include "common.h"
#include <vector>
#include <utility>

using namespace std;

class PriorityQueue
{
private:
    vector<Customer> heap;

    bool hasHigherPriority(const Customer &a, const Customer &b) const
    {
        if (a.priority != b.priority)
        {
            return a.priority > b.priority;
        }
        return a.timestamp < b.timestamp;
    }

    void heapifyUp(int index)
    {
        while (index > 0)
        {
            int parent = (index - 1) / 2;
            if (hasHigherPriority(heap[index], heap[parent]))
            {
                swap(heap[index], heap[parent]);
                index = parent;
            }
            else
            {
                break;
            }
        }
    }

    void heapifyDown(int index)
    {
        int n = (int)heap.size();
        while (true)
        {
            int left = 2 * index + 1;
            int right = 2 * index + 2;
            int best = index;

            if (left < n && hasHigherPriority(heap[left], heap[best]))
            {
                best = left;
            }
            if (right < n && hasHigherPriority(heap[right], heap[best]))
            {
                best = right;
            }

            if (best != index)
            {
                swap(heap[index], heap[best]);
                index = best;
            }
            else
            {
                break;
            }
        }
    }

public:
    void insertCustomer(Customer customer)
    {
        heap.push_back(customer);
        heapifyUp((int)heap.size() - 1);
    }

    Customer extractTop()
    {
        if (heap.empty())
        {
            return Customer{-1, "", -1, -1};
        }

        Customer top = heap[0];
        heap[0] = heap.back();
        heap.pop_back();

        if (!heap.empty())
        {
            heapifyDown(0);
        }

        return top;
    }

    bool isEmpty() const
    {
        return heap.empty();
    }

    Customer peek() const
    {
        if (heap.empty())
        {
            return Customer{-1, "", -1, -1};
        }
        return heap[0];
    }

    bool updatePriority(int customerId, int newPriority)
    {
        for (int i = 0; i < (int)heap.size(); i++)
        {
            if (heap[i].id == customerId)
            {
                int oldPriority = heap[i].priority;
                heap[i].priority = newPriority;

                if (newPriority > oldPriority)
                {
                    heapifyUp(i);
                }
                else if (newPriority < oldPriority)
                {
                    heapifyDown(i);
                }
                return true;
            }
        }
        return false;
    }
};

#endif