#ifndef BST_H
#define BST_H

// Owner: Member #6
// Part G: Sorted products - BST (insert, search, inorder)

#include "common.h"
#include <iostream>
#include <vector>
#include <algorithm>



class BST {
private:
    struct Node {
        Product data;
        Node* left;
        Node* right;
        Node(const Product& p) : data(p), left(nullptr), right(nullptr) {}
    };

    Node* root;

    // Insert recursively, ordered by product id. Returns false if id exists.
    bool insertRec(Node*& node, const Product& p) {
        if (node == nullptr) {
            node = new Node(p);
            return true;
        }
        if (p.id < node->data.id) return insertRec(node->left, p);
        if (p.id > node->data.id) return insertRec(node->right, p);
        return false; // duplicate id
    }

    Node* searchRec(Node* node, int id) const {
        if (node == nullptr || node->data.id == id) return node;
        if (id < node->data.id) return searchRec(node->left, id);
        return searchRec(node->right, id);
    }

    void inorderRec(Node* node) const {
        if (node == nullptr) return;
        inorderRec(node->left);
        cout << "ID: " << node->data.id
                  << " | Name: " << node->data.name
                  << " | Price: " << node->data.price
                  << " | Qty: " << node->data.quantity << "\n";
        inorderRec(node->right);
    }

    void collectRec(Node* node, vector<Product>& out) const {
        if (node == nullptr) return;
        collectRec(node->left, out);
        out.push_back(node->data);
        collectRec(node->right, out);
    }

    void destroy(Node* node) {
        if (node == nullptr) return;
        destroy(node->left);
        destroy(node->right);
        delete node;
    }

public:
    BST() : root(nullptr) {}
    ~BST() { destroy(root); }

    // Copying is disabled to avoid double-delete of nodes.
    BST(const BST&) = delete;
    BST& operator=(const BST&) = delete;

    bool isEmpty() const { return root == nullptr; }

    // 1) Insert product (returns false if the id already exists)
    bool insert(const Product& p) { return insertRec(root, p); }

    // 2) Search product by id (returns nullptr if not found)
    Product* search(int id) {
        Node* n = searchRec(root, id);
        return n ? &n->data : nullptr;
    }

    // 3) Inorder traversal: prints products sorted by id
    void inorder() const {
        if (root == nullptr) {
            cout << "No products to display.\n";
            return;
        }
        inorderRec(root);
    }

    // Helper for integration: sorted products as a vector
    vector<Product> getSorted() const {
        vector<Product> out;
        collectRec(root, out);
        return out;
    }

    // Helper for integration: products sorted by name (A -> Z)
    vector<Product> getSortedByName() const {
        vector<Product> out = getSorted();
        sort(out.begin(), out.end(),
             [](const Product& a, const Product& b) { return a.name < b.name; });
        return out;
    }
};

#endif
