// Owner: Leader (#8)
#include "SupermarketSystem.h"
#include <iomanip>

// ==================== Setup and input helpers ====================

SupermarketSystem::SupermarketSystem() {
    nextCustomerId = 1;
    arrivalCounter = 0;
    cartOwnerId = -1;
    dailySales = 0.0;
}

int SupermarketSystem::readInt(const string& prompt) {
    int value;

    cout << prompt;
    while (!(cin >> value)) {
        if (cin.eof())
            return 0;

        cin.clear();
        cin.ignore(10000, '\n');
        cout << "Invalid number, try again: ";
    }
    cin.ignore(10000, '\n');

    return value;
}

double SupermarketSystem::readDouble(const string& prompt) {
    double value;

    cout << prompt;
    while (!(cin >> value)) {
        if (cin.eof())
            return 0;

        cin.clear();
        cin.ignore(10000, '\n');
        cout << "Invalid number, try again: ";
    }
    cin.ignore(10000, '\n');

    return value;
}

string SupermarketSystem::readLine(const string& prompt) {
    string text;

    cout << prompt;
    getline(cin, text);

    return text;
}

// ==================== Main menu ====================

void SupermarketSystem::run() {
    int choice;

    do {
        cout << "\n";
        cout << "========================================\n";
        cout << "        SUPERMARKET MANAGEMENT SYSTEM\n";
        cout << "========================================\n";
        cout << " 1. Products (Hash Table)\n";
        cout << " 2. Customer Service Line (Queue)\n";
        cout << " 3. Express / VIP Lane (Priority Queue)\n";
        cout << " 4. Shopping Cart (Linked List)\n";
        cout << " 5. Sorted Products (BST)\n";
        cout << " 6. Restocking (Queue)\n";
        cout << " 7. Serve Next Customer (Express first)\n";
        cout << " 8. Show Daily Sales\n";
        cout << " 9. Load Sample Data\n";
        cout << " 0. Exit\n";
        cout << "========================================\n";

        choice = readInt("Enter choice: ");

        switch (choice) {
        case 1: productMenu();       break;
        case 2: customerLineMenu();  break;
        case 3: expressMenu();       break;
        case 4: cartMenu();          break;
        case 5: sortedMenu();        break;
        case 6: restockMenu();       break;
        case 7: serveNextCustomer(); break;
        case 8:
            cout << "Daily sales: $" << fixed << setprecision(2) << dailySales << "\n";
            break;
        case 9: loadSampleData();    break;
        case 0: cout << "Goodbye!\n"; break;
        default: cout << "Invalid choice.\n";
        }
    } while (choice != 0 && !cin.eof());
}

// ==================== A) Products: hash table ====================

void SupermarketSystem::productMenu() {
    int choice;

    do {
        cout << "\n--- PRODUCTS (HASH TABLE) ---\n";
        cout << "1. Add product\n";
        cout << "2. Search product by ID\n";
        cout << "3. Update price / quantity\n";
        cout << "4. Delete product\n";
        cout << "5. Show all products\n";
        cout << "0. Back\n";

        choice = readInt("Enter choice: ");

        switch (choice) {
        case 1:
            addProduct();
            break;
        case 2: {
            int id = readInt("Product ID: ");
            Product* product = products.search(id);

            if (product == nullptr)
                cout << "Product not found.\n";
            else
                printProduct(*product);
            break;
        }
        case 3:
            updateProduct();
            break;
        case 4:
            deleteProduct();
            break;
        case 5:
            showAllProducts();
            break;
        case 0:
            break;
        default:
            cout << "Invalid choice.\n";
        }
    } while (choice != 0 && !cin.eof());
}

void SupermarketSystem::addProduct() {
    int id = readInt("Product ID: ");

    if (id <= 0) {
        cout << "Product ID must be a positive number.\n";
        return;
    }
    if (products.search(id) != nullptr) {
        cout << "A product with this ID already exists.\n";
        return;
    }

    string name = readLine("Product name: ");
    double price = readDouble("Price: ");
    int quantity = readInt("Stock quantity: ");

    if (name.empty() || price < 0 || quantity < 0) {
        cout << "Invalid product data.\n";
        return;
    }

    Product product{id, name, price, quantity};
    products.insert(product);

    if (products.search(id) == nullptr) {
        cout << "The product table is full.\n";
        return;
    }

    rebuildBST();
    cout << "Product added successfully.\n";
}

void SupermarketSystem::updateProduct() {
    int id = readInt("Product ID: ");

    if (products.search(id) == nullptr) {
        cout << "Product not found.\n";
        return;
    }

    double price = readDouble("New price: ");
    int quantity = readInt("New stock quantity: ");

    if (price < 0 || quantity < 0) {
        cout << "Price and quantity cannot be negative.\n";
        return;
    }

    products.update(id, price, quantity);
    rebuildBST();
    cout << "Product updated successfully.\n";
}

void SupermarketSystem::deleteProduct() {
    int id = readInt("Product ID: ");

    if (products.search(id) == nullptr) {
        cout << "Product not found.\n";
        return;
    }

    if (cart.quantityOf(id) > 0)
        cout << "Note: this product is in the current cart.\n";

    products.remove(id);
    rebuildBST();
    cout << "Product deleted.\n";
}

void SupermarketSystem::showAllProducts() {
    bool found = false;

    cout << "\n--- ALL PRODUCTS (HASH TABLE ORDER) ---\n";

    for (int i = 0; i < products.capacity(); i++) {
        const Product* product = products.getAt(i);

        if (product != nullptr) {
            printProduct(*product);
            found = true;
        }
    }

    if (!found)
        cout << "No products in the catalog.\n";
}

void SupermarketSystem::rebuildBST() {
    sortedProducts.clear();

    for (int i = 0; i < products.capacity(); i++) {
        const Product* product = products.getAt(i);

        if (product != nullptr)
            sortedProducts.insert(*product);
    }
}

void SupermarketSystem::printProduct(const Product& product) const {
    cout << "ID: " << product.id
         << " | Name: " << product.name
         << " | Price: $" << fixed << setprecision(2) << product.price
         << " | Stock: " << product.quantity << "\n";
}

// ==================== B) Customer service line: queue ====================

void SupermarketSystem::customerLineMenu() {
    int choice;

    do {
        cout << "\n--- CUSTOMER SERVICE LINE (QUEUE) ---\n";
        cout << "1. Add customer to line\n";
        cout << "2. Serve next customer\n";
        cout << "3. Show front customer\n";
        cout << "4. Show back customer\n";
        cout << "5. Show whole line\n";
        cout << "0. Back\n";

        choice = readInt("Enter choice: ");

        switch (choice) {
        case 1:
            addNormalCustomer();
            break;
        case 2:
            normalLine.dequeue();
            break;
        case 3:
            if (normalLine.isEmpty())
                cout << "Customer line is empty.\n";
            else {
                Customer customer = normalLine.front();
                cout << "Front customer: " << customer.name
                     << " (ID " << customer.id << ")\n";
            }
            break;
        case 4:
            if (normalLine.isEmpty())
                cout << "Customer line is empty.\n";
            else {
                Customer customer = normalLine.back();
                cout << "Back customer: " << customer.name
                     << " (ID " << customer.id << ")\n";
            }
            break;
        case 5:
            normalLine.display_All_Customers();
            break;
        case 0:
            break;
        default:
            cout << "Invalid choice.\n";
        }
    } while (choice != 0 && !cin.eof());
}

void SupermarketSystem::addNormalCustomer() {
    if (normalLine.isFull()) {
        cout << "Customer line is full.\n";
        return;
    }

    string name = readLine("Customer name: ");

    if (name.empty()) {
        cout << "Customer name cannot be empty.\n";
        return;
    }

    Customer customer{nextCustomerId++, name, 0, arrivalCounter++};
    normalLine.enqueue(customer);
}

// ==================== C) Express / VIP lane: priority queue ====================

void SupermarketSystem::expressMenu() {
    int choice;

    do {
        cout << "\n--- EXPRESS / VIP LANE (PRIORITY QUEUE) ---\n";
        cout << "1. Add express / VIP customer\n";
        cout << "2. Peek next customer\n";
        cout << "3. Serve next express customer\n";
        cout << "4. Update customer priority\n";
        cout << "0. Back\n";

        choice = readInt("Enter choice: ");

        switch (choice) {
        case 1:
            addExpressCustomer();
            break;
        case 2:
            if (expressLine.isEmpty())
                cout << "Express lane is empty.\n";
            else {
                Customer customer = expressLine.peek();
                cout << "Next express customer: " << customer.name
                     << " (ID " << customer.id
                     << ", priority " << customer.priority << ")\n";
            }
            break;
        case 3:
            if (expressLine.isEmpty())
                cout << "Express lane is empty.\n";
            else {
                Customer customer = expressLine.extractTop();
                cout << "Served express customer: " << customer.name
                     << " (ID " << customer.id << ")\n";
            }
            break;
        case 4: {
            int id = readInt("Customer ID: ");
            int priority = readInt("New priority: ");

            if (priority < 0) {
                cout << "Priority cannot be negative.\n";
                break;
            }

            if (expressLine.updatePriority(id, priority))
                cout << "Priority updated.\n";
            break;
        }
        case 0:
            break;
        default:
            cout << "Invalid choice.\n";
        }
    } while (choice != 0 && !cin.eof());
}

void SupermarketSystem::addExpressCustomer() {
    if (expressLine.isFull()) {
        cout << "Express lane is full.\n";
        return;
    }

    string name = readLine("Customer name: ");

    if (name.empty()) {
        cout << "Customer name cannot be empty.\n";
        return;
    }

    int priority = readInt("Priority (higher = more urgent): ");

    if (priority < 0) {
        cout << "Priority cannot be negative.\n";
        return;
    }

    joinExpressLane(name, priority);
}

void SupermarketSystem::joinExpressLane(const string& name, int priority) {
    if (expressLine.isFull()) {
        cout << "Express lane is full.\n";
        return;
    }

    Customer customer{nextCustomerId++, name, priority, arrivalCounter++};
    expressLine.insertCustomer(customer);
    cout << customer.name << " joined the express lane. (Priority "
         << customer.priority << ")\n";
}

void SupermarketSystem::serveNextCustomer() {
    if (!expressLine.isEmpty()) {
        Customer customer = expressLine.extractTop();

        cout << "Serving express / VIP customer: " << customer.name
             << " (ID " << customer.id
             << ", priority " << customer.priority << ")\n";
    } else if (!normalLine.isEmpty()) {
        normalLine.dequeue();
    } else {
        cout << "No customers are waiting.\n";
    }
}

// ==================== E) Shopping cart: linked list ====================

void SupermarketSystem::cartMenu() {
    int choice;

    do {
        cout << "\n--- SHOPPING CART (LINKED LIST) ---\n";

        if (cartOwnerId == -1)
            cout << "Status: no active cart\n";
        else
            cout << "Status: cart for customer " << cartOwnerId
                 << " (" << cart.size() << " line(s))\n";

        cout << "1. Start new cart\n";
        cout << "2. Add item\n";
        cout << "3. Remove item quantity\n";
        cout << "4. Cancel a product line\n";
        cout << "5. View cart\n";
        cout << "6. Undo last cart action\n";
        cout << "7. Checkout cart\n";
        cout << "8. Show last cart action\n";
        cout << "0. Back\n";

        choice = readInt("Enter choice: ");

        switch (choice) {
        case 1:
            startNewCart();
            break;
        case 2:
            addToCart();
            break;
        case 3:
            removeFromCart();
            break;
        case 4:
            cancelCartLine();
            break;
        case 5:
            viewCart();
            break;
        case 6:
            undoLastAction();
            break;
        case 7:
            checkoutCart();
            break;
        case 8:
            showLastCartAction();
            break;
        case 0:
            break;
        default:
            cout << "Invalid choice.\n";
        }
    } while (choice != 0 && !cin.eof());
}

void SupermarketSystem::startNewCart() {
    int owner = readInt("Customer ID for this cart: ");

    if (owner <= 0) {
        cout << "Invalid customer ID.\n";
        return;
    }

    if (!cart.isEmpty())
        cout << "The previous cart will be cleared.\n";

    cart.clear();
    undoStack.clear();
    cartOwnerId = owner;

    cout << "New cart started for customer " << cartOwnerId << ".\n";
}

void SupermarketSystem::addToCart() {
    if (cartOwnerId == -1) {
        cout << "Start a new cart first.\n";
        return;
    }

    int id = readInt("Product ID: ");
    Product* product = products.search(id);

    if (product == nullptr) {
        cout << "Product not found.\n";
        return;
    }

    int quantity = readInt("Quantity: ");

    if (quantity <= 0) {
        cout << "Quantity must be positive.\n";
        return;
    }

    int available = product->quantity - cart.quantityOf(id);
    if (available < 0)
        available = 0;

    if (quantity > available) {
        cout << "Not enough stock. Available: " << available << "\n";
        return;
    }

    cart.addItem(*product, quantity);

    Operation operation;
    operation.type = ADD_ITEM;
    operation.customerId = cartOwnerId;
    operation.product = *product;
    operation.qty = quantity;
    undoStack.push(operation);

    cout << quantity << " x " << product->name << " added to cart.\n";
}

void SupermarketSystem::removeFromCart() {
    if (cartOwnerId == -1) {
        cout << "Start a new cart first.\n";
        return;
    }

    int id = readInt("Product ID: ");
    Product item;

    if (!cart.getItem(id, item)) {
        cout << "This product is not in the cart.\n";
        return;
    }

    int quantity = readInt("Quantity to remove: ");

    if (quantity <= 0) {
        cout << "Quantity must be positive.\n";
        return;
    }
    if (quantity > item.quantity) {
        cout << "Only " << item.quantity << " unit(s) in the cart.\n";
        return;
    }

    cart.removeQuantity(id, quantity);

    Operation operation;
    operation.type = REMOVE_ITEM;
    operation.customerId = cartOwnerId;
    operation.product = item;
    operation.qty = quantity;
    undoStack.push(operation);

    cout << "Removed " << quantity << " x " << item.name << " from cart.\n";
}

void SupermarketSystem::cancelCartLine() {
    if (cartOwnerId == -1) {
        cout << "Start a new cart first.\n";
        return;
    }

    int id = readInt("Product ID to cancel: ");
    Product item;

    if (!cart.getItem(id, item)) {
        cout << "This product is not in the cart.\n";
        return;
    }

    Operation operation;
    operation.type = CANCEL_ORDER;
    operation.customerId = cartOwnerId;
    operation.product = item;
    operation.qty = item.quantity;
    undoStack.push(operation);

    cart.removeItem(id);
    cout << "Cancelled product line: " << item.name << "\n";
}

void SupermarketSystem::viewCart() {
    if (cartOwnerId == -1) {
        cout << "No active cart. Start a new cart first.\n";
        return;
    }

    cout << "Cart owner: customer " << cartOwnerId << "\n";

    if (cart.isEmpty()) {
        cout << "The cart is empty.\n";
        return;
    }

    double total = 0.0;

    for (int i = 0; i < cart.size(); i++) {
        Product line;
        cart.getItemAt(i, line);

        Product* product = products.search(line.id);
        double price = (product != nullptr) ? product->price : line.price;
        double lineTotal = price * line.quantity;

        cout << (i + 1) << ". " << line.name
             << " | ID: " << line.id
             << " | " << line.quantity << " x $"
             << fixed << setprecision(2) << price
             << " = $" << lineTotal << "\n";

        total += lineTotal;
    }

    cout << "TOTAL: $" << fixed << setprecision(2) << total << "\n";
    cout << "Undo actions available: " << undoStack.size() << "\n";
}

void SupermarketSystem::showLastCartAction() {
    Operation operation;

    if (!undoStack.peek(operation)) {
        cout << "No cart actions recorded.\n";
        return;
    }

    cout << "Last cart action: ";

    if (operation.type == ADD_ITEM)
        cout << "ADD_ITEM";
    else if (operation.type == REMOVE_ITEM)
        cout << "REMOVE_ITEM";
    else
        cout << "CANCEL_ORDER";

    cout << " | customer " << operation.customerId
         << " | " << operation.product.name
         << " x " << operation.qty << "\n";
}

void SupermarketSystem::undoLastAction() {
    if (cartOwnerId == -1) {
        cout << "Start a new cart first.\n";
        return;
    }

    Operation operation;

    if (!undoStack.pop(operation)) {
        cout << "Nothing to undo.\n";
        return;
    }

    if (operation.customerId != cartOwnerId) {
        cout << "This action belongs to a different cart.\n";
        return;
    }

    switch (operation.type) {
    case ADD_ITEM:
        if (cart.removeQuantity(operation.product.id, operation.qty))
            cout << "Undid add: " << operation.qty << " x "
                 << operation.product.name << " removed from cart.\n";
        else
            cout << "That product is no longer in the cart.\n";
        break;

    case REMOVE_ITEM:
        cart.addItem(operation.product, operation.qty);
        cout << "Undid remove: " << operation.qty << " x "
             << operation.product.name << " restored.\n";
        break;

    case CANCEL_ORDER:
        cart.addItem(operation.product, operation.qty);
        cout << "Undid cancel: " << operation.qty << " x "
             << operation.product.name << " restored.\n";
        break;
    }
}

void SupermarketSystem::checkoutCart() {
    if (cartOwnerId == -1 || cart.isEmpty()) {
        cout << "The cart is empty. Nothing to checkout.\n";
        return;
    }

    double total = 0.0;

    // First pass: validate stock and calculate the total.
    for (int i = 0; i < cart.size(); i++) {
        Product line;
        cart.getItemAt(i, line);

        Product* product = products.search(line.id);

        if (product == nullptr) {
            cout << "Cannot checkout: product ID " << line.id
                 << " no longer exists.\n";
            return;
        }
        if (product->quantity < line.quantity) {
            cout << "Cannot checkout: not enough stock for " << product->name
                 << " (need " << line.quantity
                 << ", have " << product->quantity << ").\n";
            return;
        }

        total += product->price * line.quantity;
    }

    // Second pass: reduce the stock.
    for (int i = 0; i < cart.size(); i++) {
        Product line;
        cart.getItemAt(i, line);

        Product* product = products.search(line.id);
        product->quantity -= line.quantity;
    }

    cout << "\n--- RECEIPT (customer " << cartOwnerId << ") ---\n";

    for (int i = 0; i < cart.size(); i++) {
        Product line;
        cart.getItemAt(i, line);

        Product* product = products.search(line.id);
        double lineTotal = product->price * line.quantity;

        cout << product->name << " x " << line.quantity
             << " @ $" << fixed << setprecision(2) << product->price
             << " = $" << lineTotal << "\n";
    }

    cout << "TOTAL: $" << fixed << setprecision(2) << total << "\n";
    cout << "-----------------------------------\n";

    dailySales += total;

    cart.clear();
    undoStack.clear();
    cartOwnerId = -1;
    rebuildBST();

    cout << "Checkout complete. Thank you!\n";
}

// ==================== G) Sorted products: BST ====================

void SupermarketSystem::sortedMenu() {
    int choice;

    do {
        cout << "\n--- SORTED PRODUCTS (BST) ---\n";
        cout << "1. Show products sorted by ID\n";
        cout << "2. Search product in BST by ID\n";
        cout << "0. Back\n";

        choice = readInt("Enter choice: ");

        switch (choice) {
        case 1:
            sortedProducts.inorder();
            break;
        case 2: {
            int id = readInt("Product ID: ");
            Product* product = sortedProducts.search(id);

            if (product == nullptr)
                cout << "Product not found in the BST.\n";
            else
                printProduct(*product);
            break;
        }
        case 0:
            break;
        default:
            cout << "Invalid choice.\n";
        }
    } while (choice != 0 && !cin.eof());
}

// ==================== I) Restocking: queue ====================

void SupermarketSystem::restockMenu() {
    int choice;

    do {
        cout << "\n--- RESTOCKING QUEUE ---\n";
        cout << "1. Add product to restock queue\n";
        cout << "2. Process next restock\n";
        cout << "3. Show restock queue status\n";
        cout << "0. Back\n";

        choice = readInt("Enter choice: ");

        switch (choice) {
        case 1:
            addRestockItem();
            break;
        case 2:
            processRestock();
            break;
        case 3:
            restockLine.checkQueueStatus();
            break;
        case 0:
            break;
        default:
            cout << "Invalid choice.\n";
        }
    } while (choice != 0 && !cin.eof());
}

void SupermarketSystem::addRestockItem() {
    int id = readInt("Product ID: ");
    Product* product = products.search(id);

    if (product == nullptr) {
        cout << "Product not found. Add it to the catalog first.\n";
        return;
    }

    int quantity = readInt("Quantity to restock: ");

    if (quantity <= 0) {
        cout << "Quantity must be positive.\n";
        return;
    }

    Product restock = *product;
    restock.quantity = quantity;
    restockLine.addQueue(restock);
}

void SupermarketSystem::processRestock() {
    if (restockLine.isEmptyQueue()) {
        cout << "Restock queue is empty.\n";
        return;
    }

    Product restock = restockLine.deleteQueue();
    Product* product = products.search(restock.id);

    if (product != nullptr) {
        product->quantity += restock.quantity;
        cout << "Stock updated: " << product->name
             << " now has " << product->quantity << " unit(s).\n";
    } else {
        products.insert(restock);
        cout << "Product was no longer in the catalog; re-added with "
             << restock.quantity << " unit(s).\n";
    }

    rebuildBST();
}

// ==================== Sample data ====================

void SupermarketSystem::loadSampleData() {
    if (products.search(101) != nullptr) {
        cout << "Sample data is already loaded.\n";
        return;
    }

    products.insert({101, "Milk", 2.50, 20});
    products.insert({205, "Bread", 1.75, 15});
    products.insert({310, "Eggs", 4.00, 30});
    products.insert({420, "Rice", 5.25, 10});
    products.insert({555, "Chocolate", 3.99, 25});
    rebuildBST();

    showAllProducts();

    if (!normalLine.isFull())
        normalLine.enqueue({nextCustomerId++, "Mariam", 0, arrivalCounter++});
    if (!normalLine.isFull())
        normalLine.enqueue({nextCustomerId++, "Mohab", 0, arrivalCounter++});
    if (!normalLine.isFull())
        normalLine.enqueue({nextCustomerId++, "Malak", 0, arrivalCounter++});
    if (!normalLine.isFull())
        normalLine.enqueue({nextCustomerId++, "Basmla", 0, arrivalCounter++});
    if (!normalLine.isFull())
        normalLine.enqueue({nextCustomerId++, "Salma", 0, arrivalCounter++});
    if (!normalLine.isFull())
        normalLine.enqueue({nextCustomerId++, "Rawan", 0, arrivalCounter++});

    joinExpressLane("VIP Omar", 10);
    joinExpressLane("Express Yousef", 5);

    cout << "Sample data loaded: 5 products, 6 regular customers, 2 express customers.\n";
}
