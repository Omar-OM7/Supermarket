#ifndef BST_H
#define BST_H

#include "common.h"
#include <cctype>

class BST {
private:

    struct Node {
        Product info;
        Node* llink;
        Node* rlink;
        Node* nameLeft;
        Node* nameRight;
    };

    Node* root;
    Node* rootByName;

    string toLower(string text) {
        for (int i = 0; i < text.length(); i++) {
            text[i] = static_cast<char>(
                std::tolower(static_cast<unsigned char>(text[i]))
            );
        }

        return text;
    }

    void insertByID(Node*& treeRoot, Node* newNode) {

        Node* current;
        Node* parent = nullptr;

        if (treeRoot == nullptr) {
            treeRoot = newNode;
        }
        else {
            current = treeRoot;

            while (current != nullptr) {

                parent = current;

                if (newNode->info.id < current->info.id) {
                    current = current->llink;
                }
                else {
                    current = current->rlink;
                }
            }

            if (newNode->info.id < parent->info.id) {
                parent->llink = newNode;
            }
            else {
                parent->rlink = newNode;
            }
        }
    }

    void insertByName(Node*& treeRoot, Node* newNode) {

        Node* current;
        Node* parent = nullptr;

        if (treeRoot == nullptr) {
            treeRoot = newNode;
        }
        else {
            current = treeRoot;

            while (current != nullptr) {

                parent = current;

                if (toLower(newNode->info.name) <
                    toLower(current->info.name)) {

                    current = current->nameLeft;
                }
                else if (toLower(newNode->info.name) >
                         toLower(current->info.name)) {

                    current = current->nameRight;
                }
                else if (newNode->info.id < current->info.id) {

                    current = current->nameLeft;
                }
                else {

                    current = current->nameRight;
                }
            }

            if (toLower(newNode->info.name) <
                toLower(parent->info.name)) {

                parent->nameLeft = newNode;
            }
            else if (toLower(newNode->info.name) >
                     toLower(parent->info.name)) {

                parent->nameRight = newNode;
            }
            else if (newNode->info.id < parent->info.id) {

                parent->nameLeft = newNode;
            }
            else {

                parent->nameRight = newNode;
            }
        }
    }

    Node* searchByID(Node* current, int searchID) {
        if (current == nullptr) {
            return nullptr;
        }

        if (current->info.id == searchID) {
            return current;
        }

        if (searchID < current->info.id) {
            return searchByID(current->llink, searchID);
        }

        return searchByID(current->rlink, searchID);
    }

    Node* searchName(Node* current, string targetName) {
        if (current == nullptr) {
            return nullptr;
        }

        string currentName = toLower(current->info.name);
        targetName = toLower(targetName);

        if (currentName == targetName) {
            return current;
        }

        if (targetName < currentName) {
            return searchName(current->nameLeft, targetName);
        }

        return searchName(current->nameRight, targetName);
    }

    void inorderByID(Node* current) {
        if (current == nullptr) {
            return;
        }

        inorderByID(current->llink);

        cout << "ID: " << current->info.id
             << " | Name: " << current->info.name
             << " | Price: " << current->info.price
             << " | Quantity: " << current->info.quantity
             << endl;

        inorderByID(current->rlink);
    }

    void inorderByNameHelper(Node* current) {
        if (current == nullptr) {
            return;
        }

        inorderByNameHelper(current->nameLeft);

        cout << "Name: " << current->info.name
             << " | ID: " << current->info.id
             << " | Price: " << current->info.price
             << " | Quantity: " << current->info.quantity
             << endl;

        inorderByNameHelper(current->nameRight);
    }

    void destroyTree(Node* current) {
        if (current == nullptr) {
            return;
        }

        destroyTree(current->llink);
        destroyTree(current->rlink);

        delete current;
    }

public:

    BST() {
        root = nullptr;
        rootByName = nullptr;
    }

    BST(const BST&) = delete;
    BST& operator=(const BST&) = delete;

    bool insert(const Product& item) {
        if (search(item.id) != nullptr) {
            return false;
        }

        Node* newNode = new Node;

        newNode->info = item;
        newNode->llink = nullptr;
        newNode->rlink = nullptr;
        newNode->nameLeft = nullptr;
        newNode->nameRight = nullptr;

        insertByID(root, newNode);
        insertByName(rootByName, newNode);

        return true;
    }

    Product* search(int searchID) {
        Node* result = searchByID(root, searchID);

        if (result == nullptr) {
            return nullptr;
        }

        return &(result->info);
    }

    Product* searchByName(string name) {
        Node* result = searchName(rootByName, name);

        if (result == nullptr) {
            return nullptr;
        }

        return &(result->info);
    }

    void inorder() {
        if (root == nullptr) {
            cout << "The product tree is empty." << endl;
            return;
        }

        inorderByID(root);
    }

    void inorderByName() {
        if (rootByName == nullptr) {
            cout << "The name-based product tree is empty." << endl;
            return;
        }

        inorderByNameHelper(rootByName);
    }

    ~BST() {
        destroyTree(root);

        root = nullptr;
        rootByName = nullptr;
    }
};

#endif
