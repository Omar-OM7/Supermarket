// Owner: Member #1
#include "HashTable.h"
#include <iomanip>
#include <utility>

bool HashTable::isPrime(int n) {
    if (n <= 1) return false;
    if (n <= 3) return true;
    if (n % 2 == 0 || n % 3 == 0) return false;
    for (int i = 5; i <= n / i; i += 6) {
        if (n % i == 0 || n % (i + 2) == 0) {
            return false;
        }
    }
    return true;
}

int HashTable::nextPrime(int n) {
    if (n <= 2) return 2;
    int candidate = (n % 2 == 0) ? n + 1 : n;
    while (!isPrime(candidate)) {
        candidate += 2;
    }
    return candidate;
}

HashTable::HashTable(int initialCapacity) : buckets(nullptr), capacity(0), count(0) {
    if (initialCapacity <= 0) {
        initialCapacity = 101;
    }
    capacity = nextPrime(initialCapacity);
    buckets = new HashNode*[capacity]();
}

HashTable::~HashTable() {
    clear();
    delete[] buckets;
    buckets = nullptr;
    capacity = 0;
}

void HashTable::copyFrom(const HashTable& other) {
    capacity = other.capacity;
    count = other.count;
    buckets = new HashNode*[capacity]();

    for (int i = 0; i < capacity; i++) {
        HashNode* src = other.buckets[i];
        HashNode* tail = nullptr;
        while (src != nullptr) {
            HashNode* copyNode = new HashNode(src->data);
            if (buckets[i] == nullptr) {
                buckets[i] = copyNode;
            } else {
                tail->next = copyNode;
            }
            tail = copyNode;
            src = src->next;
        }
    }
}

HashTable::HashTable(const HashTable& other) : buckets(nullptr), capacity(0), count(0) {
    copyFrom(other);
}

HashTable& HashTable::operator=(const HashTable& other) {
    if (this == &other) {
        return *this;
    }
    HashTable temp(other);
    std::swap(buckets, temp.buckets);
    std::swap(capacity, temp.capacity);
    std::swap(count, temp.count);
    return *this;
}

int HashTable::hashFunction(int id) const {
    long long key = static_cast<long long>(id);
    if (key < 0) {
        key = -key;
    }
    return static_cast<int>(key % capacity);
}

HashTable::HashNode* HashTable::findNode(int id) const {
    int idx = hashFunction(id);
    HashNode* curr = buckets[idx];
    while (curr != nullptr) {
        if (curr->data.id == id) {
            return curr;
        }
        curr = curr->next;
    }
    return nullptr;
}

void HashTable::rehash(int newCapacity) {
    HashNode** newBuckets = new HashNode*[newCapacity]();
    int oldCapacity = capacity;
    capacity = newCapacity;

    for (int i = 0; i < oldCapacity; i++) {
        HashNode* curr = buckets[i];
        while (curr != nullptr) {
            HashNode* nextNode = curr->next;
            int newIdx = hashFunction(curr->data.id);
            curr->next = newBuckets[newIdx];
            newBuckets[newIdx] = curr;
            curr = nextNode;
        }
    }

    delete[] buckets;
    buckets = newBuckets;
}

bool HashTable::insert(const Product& product) {
    if (product.price < 0.0 || product.quantity < 0) {
        return false;
    }
    if (findNode(product.id) != nullptr) {
        return false;
    }

    if (static_cast<double>(count + 1) / capacity > MAX_LOAD_FACTOR) {
        rehash(nextPrime(capacity * 2));
    }

    int idx = hashFunction(product.id);
    HashNode* newNode = new HashNode(product);
    newNode->next = buckets[idx];
    buckets[idx] = newNode;
    count++;
    return true;
}

Product* HashTable::search(int id) {
    HashNode* node = findNode(id);
    return node ? &node->data : nullptr;
}

const Product* HashTable::search(int id) const {
    HashNode* node = findNode(id);
    return node ? &node->data : nullptr;
}

bool HashTable::remove(int id) {
    int idx = hashFunction(id);
    HashNode* curr = buckets[idx];
    HashNode* prev = nullptr;

    while (curr != nullptr) {
        if (curr->data.id == id) {
            if (prev == nullptr) {
                buckets[idx] = curr->next;
            } else {
                prev->next = curr->next;
            }
            delete curr;
            count--;
            return true;
        }
        prev = curr;
        curr = curr->next;
    }

    return false;
}

bool HashTable::updatePrice(int id, double newPrice) {
    if (newPrice < 0.0) {
        return false;
    }
    HashNode* node = findNode(id);
    if (node == nullptr) {
        return false;
    }
    node->data.price = newPrice;
    return true;
}

bool HashTable::updateQuantity(int id, int newQuantity) {
    if (newQuantity < 0) {
        return false;
    }
    HashNode* node = findNode(id);
    if (node == nullptr) {
        return false;
    }
    node->data.quantity = newQuantity;
    return true;
}

bool HashTable::update(int id, double newPrice, int newQuantity) {
    if (newPrice < 0.0 || newQuantity < 0) {
        return false;
    }
    HashNode* node = findNode(id);
    if (node == nullptr) {
        return false;
    }
    node->data.price = newPrice;
    node->data.quantity = newQuantity;
    return true;
}

bool HashTable::adjustQuantity(int id, int delta) {
    HashNode* node = findNode(id);
    if (node == nullptr) {
        return false;
    }
    long long updated = static_cast<long long>(node->data.quantity) + delta;
    if (updated < 0) {
        return false;
    }
    node->data.quantity = static_cast<int>(updated);
    return true;
}

bool HashTable::contains(int id) const {
    return findNode(id) != nullptr;
}

bool HashTable::isEmpty() const {
    return count == 0;
}

int HashTable::size() const {
    return count;
}

int HashTable::getCapacity() const {
    return capacity;
}

double HashTable::getLoadFactor() const {
    if (capacity == 0) {
        return 0.0;
    }
    return static_cast<double>(count) / capacity;
}

vector<Product> HashTable::getAllProducts() const {
    vector<Product> result;
    result.reserve(static_cast<size_t>(count));
    for (int i = 0; i < capacity; i++) {
        HashNode* curr = buckets[i];
        while (curr != nullptr) {
            result.push_back(curr->data);
            curr = curr->next;
        }
    }
    return result;
}

void HashTable::clear() {
    for (int i = 0; i < capacity; i++) {
        HashNode* curr = buckets[i];
        while (curr != nullptr) {
            HashNode* nextNode = curr->next;
            delete curr;
            curr = nextNode;
        }
        buckets[i] = nullptr;
    }
    count = 0;
}

void HashTable::display() const {
    cout << "========================================================\n";
    cout << " Product Inventory - Hash Table (" << count << " product(s))\n";
    cout << "========================================================\n";
    if (isEmpty()) {
        cout << "No products in inventory.\n";
    } else {
        ios_base::fmtflags oldFlags = cout.flags();
        streamsize oldPrecision = cout.precision();
        cout << fixed << setprecision(2);
        for (int i = 0; i < capacity; i++) {
            HashNode* curr = buckets[i];
            while (curr != nullptr) {
                cout << "ID: " << curr->data.id
                     << " | Name: " << curr->data.name
                     << " | Price: $" << curr->data.price
                     << " | Qty: " << curr->data.quantity << "\n";
                curr = curr->next;
            }
        }
        cout.flags(oldFlags);
        cout.precision(oldPrecision);
    }
    cout << "========================================================\n";
}
