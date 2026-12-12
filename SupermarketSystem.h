#ifndef SUPERMARKETSYSTEM_H
#define SUPERMARKETSYSTEM_H

// Owner: Leader (#8)
// Controller: connects all modules together

#include "common.h"
#include "HashTable.h"
#include "Queue.h"
#include "PriorityQueue.h"
#include "Stack.h"
#include "CartList.h"
#include "BST.h"
#include "RestockQueue.h"

class SupermarketSystem {
private:
    HashTable     products;
    BST           sortedProducts;
    CustomerQueue normalLine;
    PriorityQueue expressLine;
    Stack         undoStack;
    CartList      cart;
    RestockQueue  restockLine;

    int    nextCustomerId;
    int    arrivalCounter;
    int    cartOwnerId;
    double dailySales;

    // Submenus
    void productMenu();
    void customerLineMenu();
    void expressMenu();
    void cartMenu();
    void sortedMenu();
    void restockMenu();

    // Product operations
    void addProduct();
    void updateProduct();
    void deleteProduct();
    void showAllProducts();
    void rebuildBST();
    void printProduct(const Product& product) const;

    // Customer operations
    void addNormalCustomer();
    void addExpressCustomer();
    void joinExpressLane(const string& name, int priority);
    void serveNextCustomer();

    // Cart operations
    void startNewCart();
    void addToCart();
    void removeFromCart();
    void cancelCartLine();
    void viewCart();
    void showLastCartAction();
    void undoLastAction();
    void checkoutCart();

    // Restock operations
    void addRestockItem();
    void processRestock();

    // Input helpers
    int    readInt(const string& prompt);
    double readDouble(const string& prompt);
    string readLine(const string& prompt);

public:
    SupermarketSystem();

    void run();
    void loadSampleData();
};

#endif
