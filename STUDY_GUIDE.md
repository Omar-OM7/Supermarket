# Supermarket Management System — Study Guide

One controller, seven data structures, one menu.

## The project in 60 seconds

`main()` creates a `SupermarketSystem` and calls `run()`. The controller owns every structure and connects them:

```text
main.cpp
   |
SupermarketSystem
   |-- HashTable      products by ID
   |-- BST            products sorted by ID
   |-- CustomerQueue  normal line (FIFO)
   |-- PriorityQueue  express/VIP line (max-heap)
   |-- Stack          undo history
   |-- CartList       current shopping cart
   +-- RestockQueue   products waiting to be restocked
```

Each menu item uses one structure; product changes also refresh the BST.

## Files

| File | Job |
|---|---|
| `common.h` | Shared `Product`, `Customer`, `Operation` structs |
| `HashTable.h/.cpp` | Task A — products by ID |
| `Queue.h` | Task B — normal customer line |
| `PriorityQueue.h` | Task C — express/VIP lane |
| `Stack.h` | Task D — undo |
| `CartList.h` | Task E — shopping cart |
| `BST.h` | Task G — sorted products |
| `RestockQueue.h` | Task I — restocking |
| `SupermarketSystem.h/.cpp` | Menus + connects everything |
| `main.cpp` | Starts the program |

## Shared data

```cpp
Product  { id, name, price, quantity }
Customer { id, name, priority, timestamp }
Operation{ type, customerId, product, qty }
```

`OperationType` is `ADD_ITEM`, `REMOVE_ITEM`, or `CANCEL_ORDER`.

## The seven structures

### A) HashTable — product lookup

- Array of 100 `Product` + `status[100]`: `0 = Empty`, `1 = Full`, `2 = Deleted`.
- Hash: `id % 100`. Collisions use **linear probing** (next slot, wrapping).
- `search` walks slots until an **Empty** slot.
- `remove` marks the slot **Deleted** (tombstone), it does not clear it.
- `insert` calls `search` first: update if found, otherwise probe for a free slot.
- `update` changes price/quantity; `getAt`/`capacity` let the controller list and rebuild the BST.

**Why 100?** It keeps the table simple: fixed size, no resizing, no rehashing, no dynamic allocation. It is far larger than the demo catalog (5 products), so the load factor stays low and linear probing stays fast. `id % 100` is also short and easy to explain. The trade-off is a hard cap of 100 products; a real system would grow the table (usually to a prime size) when it gets full.

**Why tombstone?** If `remove` set the slot to Empty, searches for later items in the same probe cluster would stop too early.

**Why search before insert?** Otherwise a new copy can be placed in an earlier tombstone while the old copy still exists later. Deleting one leaves the stale duplicate visible.

### B) CustomerQueue — normal line

- Circular array of **20** customers with `front`, `rear`, `count`.
- `enqueue` at the rear, `dequeue` from the front → **FIFO**.
- `front()`, `back()`, `isEmpty()`, `isFull()`, `display_All_Customers()`.
- All operations are `O(1)`.

### C) PriorityQueue — express / VIP lane

- Array-based **max-heap** of customers.
- Higher `priority` wins. Equal priority → **earlier `timestamp`** wins.
- `insertCustomer`: append, then `moveUp`.
- `extractTop`: take the root, move the last item to the root, then `moveDown`.
- `peek`, `updatePriority` (find by ID, change, then `moveUp` or `moveDown`).

### D) Stack — undo

- Dynamic array of `Operation`, starts at 10 slots and doubles when full.
- `push`, `pop`, `peek`, `size`, `clear` → **LIFO**.
- The cart pushes one operation per action, so undo always reverses the last action.

### E) CartList — shopping cart

- Singly linked list: `Node { Product item; Node* next; }`.
- `addItem` merges quantities when the product is already in the cart.
- `removeQuantity`, `removeItem`, `getItem`, `getItemAt`, `quantityOf`, `clear`, `display`.
- Dynamic size with no fixed limit; finding an item is `O(n)`.

### G) BST — sorted products

- Binary search tree ordered by **product ID**.
- `insert` refuses duplicate IDs, `search(id)`, `inorder()` prints sorted order.
- No delete operation: after any product change the controller calls `rebuildBST()`, which clears the tree and re-inserts every hash-table product.

### I) RestockQueue — restocking

- Linked FIFO queue of `Product` copies.
- `addQueue`, `deleteQueue`, `isEmptyQueue`, `checkQueueStatus`.
- Processing adds the restock quantity to the product's stock.

## How the menus map

| Menu | Structure | Main actions |
|---|---|---|
| 1 Products | HashTable | add, search, update, delete, show all |
| 2 Service line | CustomerQueue | add, serve, front, back, show line |
| 3 Express/VIP | PriorityQueue | add, peek, serve, update priority |
| 4 Cart | CartList + Stack | start, add, remove, cancel, view, undo, checkout |
| 5 Sorted | BST | show sorted, search |
| 6 Restock | RestockQueue | add, process, status |
| 7 Serve next | PQ then Queue | express first, then normal |
| 8 Daily sales | controller | total from checkouts |
| 9 Sample data | all | 5 products + 8 customers |

## Key flows

**Add / update / delete product**
HashTable operation → `rebuildBST()` so the sorted view stays correct.

**Add to cart**
Find product → validate quantity → `available = stock - quantity already in cart` → `cart.addItem` → push `ADD_ITEM` on the undo stack.

**Undo**
Pop one `Operation` and reverse it:
`ADD_ITEM` → remove that quantity; `REMOVE_ITEM` / `CANCEL_ORDER` → add it back.

The stack is cleared when a new cart starts and after checkout.

**Checkout**
1. First pass: every line must exist and have enough stock.
2. Second pass: deduct stock.
3. Print receipt, add total to `dailySales`.
4. Clear cart + undo stack, reset cart owner, `rebuildBST()`.

**Serve next customer**
`PriorityQueue` is served first; if it is empty, dequeue from the normal `CustomerQueue`.

## Complexity

| Operation | Structure | Time |
|---|---|---|
| Product search/insert/delete | HashTable | `O(1)` average, `O(n)` worst |
| Sorted display | BST inorder | `O(n)` |
| BST search | BST | `O(log n)` average, `O(n)` worst |
| Enqueue/dequeue | CustomerQueue | `O(1)` |
| Peek | PriorityQueue | `O(1)` |
| Insert/extract | PriorityQueue | `O(log n)` |
| Update priority | PriorityQueue | `O(n)` to find + `O(log n)` to fix |
| Push/pop | Stack | `O(1)` amortized |
| Cart add/remove/find | CartList | `O(n)` |
| Restock enqueue/dequeue | RestockQueue | `O(1)` |

## Likely discussion questions

1. **Why a hash table for products?** Fast lookup by ID, average `O(1)`.
2. **How are collisions handled?** Linear probing to the next free slot.
3. **Why mark deleted slots instead of emptying them?** Empty means "stop searching"; a tombstone keeps the probe chain alive.
4. **Why does insert search first?** To update an existing ID instead of creating a duplicate after a tombstone.
5. **Difference between the two queues?** Normal line is FIFO; express is a max-heap by priority.
6. **How are ties broken in the heap?** Earlier arrival timestamp is served first.
7. **Why a stack for undo?** Undo is last-in-first-out.
8. **Why a linked list for the cart?** Dynamic size; adding/removing nodes does not shift elements.
9. **Why a BST if the hash table already stores products?** The BST provides sorted traversal by ID; the hash table cannot.
10. **Why rebuild instead of BST delete?** Simpler and less error-prone; the catalog is small.
11. **How is overselling prevented?** Checkout validates all lines before deducting any stock.
12. **What if a product is deleted while in a cart?** The cart keeps a snapshot, but checkout refuses because the product no longer exists.

## Demo script (2 minutes)

1. `9` load sample data — shows products and all eight customers.
2. `1 → 2` search `101`; `1 → 3` update `101` price `2.99`, stock `25`.
3. `5 → 1` show products sorted by ID.
4. `2 → 5` show the normal line; `2 → 2` serve Mariam.
5. `3 → 2` peek VIP Omar; `3 → 3` serve him.
6. `4 → 1` start cart for customer `1`; add `101` ×2 and `205` ×1; view; undo; checkout.
7. `6 → 1` restock `101` with `10`; `6 → 2` process it.
8. `8` show daily sales.

## Honest limitations

- In-memory only; data is lost on exit.
- Hash table is fixed at 100 slots and the normal queue at 20.
- Cart owner is just a customer ID label, not linked to a customer record.
- BST is rebuilt after product changes instead of using delete.
