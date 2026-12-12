#ifndef CARTLIST_H
#define CARTLIST_H

#include "common.h"

class CartList
{
private:
    struct Node
    {
        Product item;
        Node *next;
    };

    Node *head;
    int count;

    Node *find(int id) const
    {
        Node *current = head;
        while (current != nullptr)
        {
            if (current->item.id == id)
                return current;
            current = current->next;
        }
        return nullptr;
    }

public:
    CartList()
    {
        head = nullptr;
        count = 0;
    }

    CartList(const CartList &) = delete;
    CartList &operator=(const CartList &) = delete;

    ~CartList()
    {
        clear();
    }

    bool isEmpty() const
    {
        return head == nullptr;
    }

    int size() const
    {
        return count;
    }

    int quantityOf(int id) const
    {
        Node *node = find(id);
        return node == nullptr ? 0 : node->item.quantity;
    }

    bool getItem(int id, Product &out) const
    {
        Node *node = find(id);
        if (node == nullptr)
            return false;
        out = node->item;
        return true;
    }

    bool getItemAt(int index, Product &out) const
    {
        if (index < 0)
            return false;

        Node *current = head;
        int i = 0;
        while (current != nullptr)
        {
            if (i == index)
            {
                out = current->item;
                return true;
            }
            current = current->next;
            i++;
        }
        return false;
    }

    bool addItem(const Product &product, int quantity)
    {
        if (quantity <= 0)
            return false;

        Node *existing = find(product.id);
        if (existing != nullptr)
        {
            existing->item.quantity += quantity;
            return true;
        }

        Node *newNode = new Node;
        newNode->item = product;
        newNode->item.quantity = quantity;
        newNode->next = nullptr;

        if (head == nullptr)
        {
            head = newNode;
        }
        else
        {
            Node *last = head;
            while (last->next != nullptr)
                last = last->next;
            last->next = newNode;
        }

        count++;
        return true;
    }

    bool removeItem(int id)
    {
        Node *previous = nullptr;
        Node *current = head;

        while (current != nullptr && current->item.id != id)
        {
            previous = current;
            current = current->next;
        }

        if (current == nullptr)
            return false;

        if (previous == nullptr)
            head = current->next;
        else
            previous->next = current->next;

        delete current;
        count--;
        return true;
    }

    bool removeQuantity(int id, int quantity)
    {
        if (quantity <= 0)
            return false;

        Node *node = find(id);
        if (node == nullptr)
            return false;

        if (node->item.quantity > quantity)
        {
            node->item.quantity -= quantity;
            return true;
        }

        return removeItem(id);
    }

    void clear()
    {
        Node *current = head;
        while (current != nullptr)
        {
            Node *next = current->next;
            delete current;
            current = next;
        }
        head = nullptr;
        count = 0;
    }

    double total() const
    {
        double sum = 0.0;
        Node *current = head;
        while (current != nullptr)
        {
            sum += current->item.price * current->item.quantity;
            current = current->next;
        }
        return sum;
    }

    void traverse() const
    {
        if (head == nullptr)
        {
            cout << "The cart is empty." << endl;
            return;
        }

        Node *current = head;
        int number = 1;
        while (current != nullptr)
        {
            const Product &p = current->item;
            cout << number << ". " << p.name
                 << " | ID: " << p.id
                 << " | " << p.quantity << " x " << p.price
                 << " = " << p.price * p.quantity << endl;
            current = current->next;
            number++;
        }
    }

    void display() const
    {
        cout << "SHOPPING CART (" << count << " product line(s))" << endl;
        traverse();
        if (head != nullptr)
            cout << "TOTAL: " << total() << " $" << endl;
    }
};

#endif