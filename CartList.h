#ifndef CARTLIST_H
#define CARTLIST_H

// Owner: Salma Mohammed Abdelnasser
// Part E: Shopping cart - Single Linked List (add, remove, traverse)

/*CartList is one customers cart, seeing as it grows and shrinks, a linked list is better to use
a double linked list would just add extra pointers for the ability to traverse the list backward which isnt really needed*/

#include "common.h"

class CartList
{
private:
    struct Node
    {
        Product item; // (id, name, price, quantity) where quantity is the cart quanity not stock quanity
        Node *next;
    };

    Node *head; // pointer to first node
    int count;  // distinct items count, any function that adds or removes distinct items MUST update it

    Node *find(int id) const
    {
        for (Node *cur = head; cur != nullptr; cur = cur->next)
        {
            if (cur->item.id == id)
                return cur;
        }
        return nullptr;
    }

    /* copyFrom: deep-copy helper, used only by the copy constructor and operator=
    used when a CartList is copied: "CartList b = a;", "b = a;"
    Why: head is a raw pointer, so the compiler's default copy would copy only the pointer (shallow copy).
    Two carts would then share the same nodes, and both destructors would delete them (double delete -> crash).
    Here we allocate NEW nodes, so every cart owns its own list.
    cart being filled must be empty*/

    void copyFrom(const CartList &cartToCopy)
    {
        Node *tail = nullptr; // points to last node built so far, so i can add from end
        for (Node *cur = cartToCopy.head; cur != nullptr; cur = cur->next)
        {
            Node *node = new Node{cur->item, nullptr}; // create a new node from the cartToCopy node to attach
            if (tail == nullptr)
                head = node; // the first time, make head the new node
            else
                tail->next = node; // else, make the last node built point to new node
            tail = node;           // make tail equals the last node built
            count++;
        }
    }

public:
    //======constructor, deep copy constructor, operator= and destructor=======

    // CartList b;
    CartList()
    {
        head = nullptr;
        count = 0;
    }

    // CartList b = a; CartList b(a);
    CartList(const CartList &other)
    {
        head = nullptr;
        count = 0;
        copyFrom(other);
    }

    // d = a; d already exists, used on assignment operator =
    CartList &operator=(const CartList &other)
    {
        if (this == &other)
            return *this; // guard against: cart = cart
        clear();
        copyFrom(other);
        return *this;
    }

    ~CartList() { clear(); }

    //======status checkers=======
    bool isEmpty() const { return head == nullptr; }

    int size() const { return count; }

    int unitCount() const
    {
        int sum = 0;
        for (Node *cur = head; cur != nullptr; cur = cur->next)
        {
            sum += cur->item.quantity;
        }
        return sum;
    }

    //======Lookup=======
    bool contains(int id) const { return find(id) != nullptr; }

    int quantityOf(int id) const
    {
        Node *node = find(id);
        return node ? node->item.quantity : 0;
    }

    // used for undo logic, called before removing items
    bool getItem(int id, Product &out) const
    {
        Node *node = find(id);
        if (node == nullptr)
            return false;
        out = node->item;
        return true;
    }

    // find nth product
    bool getItemAt(int index, Product &out) const
    {
        if (index < 0)
            return false;
        int i = 0;
        for (Node *cur = head; cur != nullptr; cur = cur->next)
        {
            if (i == index)
            {
                out = cur->item;
                return true;
            }
            i++;
        }
        return false;
    }

    //======Changing cart=======

    // add product to cart or increase its quantity if its already there
    bool addItem(const Product &product, int quantity)
    {
        if (quantity <= 0)
            return false;

        if (Node *existing = find(product.id))
        {
            existing->item.quantity += quantity;
            return true;
        }

        Node *node = new Node{product, nullptr};
        node->item.quantity = quantity;

        if (head == nullptr)
        {
            head = node;
        }
        else
        {
            Node *last = head;
            while (last->next != nullptr)
                last = last->next;
            last->next = node;
        }
        count++;
        return true;
    }

    // Remove a whole product line
    bool removeItem(int id)
    {
        Node *prev = nullptr;
        Node *cur = head;
        while (cur != nullptr && cur->item.id != id)
        {
            prev = cur;
            cur = cur->next;
        }
        if (cur == nullptr)
            return false;

        if (prev == nullptr)
            head = cur->next;
        else
            prev->next = cur->next;
        delete cur;
        count--;
        return true;
    }

    // remove quantity of a certain product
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

    // Delete every node.
    void clear()
    {
        Node *cur = head;
        while (cur != nullptr)
        {
            Node *next = cur->next; // save before deleting
            delete cur;
            cur = next;
        }
        head = nullptr;
        count = 0;
    }

    // ---------- Totals and printing ----------
    // Total price of everything in the cart.
    double total() const
    {
        double sum = 0.0;
        for (Node *cur = head; cur != nullptr; cur = cur->next)
        {
            sum += cur->item.price * cur->item.quantity;
        }
        return sum;
    }

    void traverse() const
    {
        if (isEmpty())
        {
            cout << "The cart is empty.\n";
            return;
        }
        const Node *current = head; // start at the first node
        int number = 1;
        while (current != nullptr)
        {
            const Product &p = current->item;
            cout << number << ". " << p.name << " | id " << p.id
                 << " | " << p.quantity << " x " << p.price
                 << " = " << p.price * p.quantity << "\n";
            current = current->next; // move to the next node
            number++;
        }
    }

    void display() const
    {
        cout << "SHOPPING CART (" << count << " product line(s))\n";
        traverse();
        if (!isEmpty())
            cout << "TOTAL: " << total() << " $\n";
    }
};

#endif