#ifndef BST_H
#define BST_H

#include "common.h"

class BST {
private:
    struct Node {
        Product info;
        Node* left;
        Node* right;
    };

    Node* root;

    Node* insertNode(Node* current, const Product& item) {
        if (current == nullptr) {
            Node* newNode = new Node;
            newNode->info = item;
            newNode->left = nullptr;
            newNode->right = nullptr;
            return newNode;
        }

        if (item.id < current->info.id)
            current->left = insertNode(current->left, item);
        else if (item.id > current->info.id)
            current->right = insertNode(current->right, item);

        return current;
    }

    Node* searchNode(Node* current, int id) {
        if (current == nullptr)
            return nullptr;

        if (id == current->info.id)
            return current;

        if (id < current->info.id)
            return searchNode(current->left, id);

        return searchNode(current->right, id);
    }

    void inorderNode(Node* current) const {
        if (current == nullptr)
            return;

        inorderNode(current->left);

        cout << "ID: " << current->info.id
             << " | Name: " << current->info.name
             << " | Price: " << current->info.price
             << " | Quantity: " << current->info.quantity
             << endl;

        inorderNode(current->right);
    }

    void destroy(Node* current) {
        if (current == nullptr)
            return;

        destroy(current->left);
        destroy(current->right);
        delete current;
    }

public:
    BST() {
        root = nullptr;
    }

    BST(const BST&) = delete;
    BST& operator=(const BST&) = delete;

    ~BST() {
        clear();
    }

    bool insert(const Product& item) {
        if (search(item.id) != nullptr)
            return false;

        root = insertNode(root, item);
        return true;
    }

    Product* search(int id) {
        Node* result = searchNode(root, id);
        if (result == nullptr)
            return nullptr;
        return &(result->info);
    }

    void inorder() const {
        if (root == nullptr) {
            cout << "The product tree is empty." << endl;
            return;
        }
        inorderNode(root);
    }

    void clear() {
        destroy(root);
        root = nullptr;
    }
};

#endif
