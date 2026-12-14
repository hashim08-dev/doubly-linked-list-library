# Doubly Linked List Library (`dlist`)

A beginner-friendly, C-style doubly linked list written from scratch in C++. It stores raw bytes, so it can hold any kind of data, and it manages all of its own memory. It uses 1-based positions and reports errors with return codes instead of crashing.

## Features

* **Works With Any Data Type:** Pass the size of one element to `createList`, then insert the address of your data. Integers, structs and char arrays all work.
* **The List Owns Its Data:** Every insert stores a *copy* of your data. Deleting an element, clearing the list or destroying the list frees that copy automatically, so you never `delete` or `free` stored data yourself.
* **1-Based Indexing:** Positions start at `1` instead of `0`.
* **Opaque Handles:** The node structure is hidden in `list.cpp`. Users only see `dlist` and `ListIterator` pointers.
* **Traversal Without Nodes:** An iterator moves forwards and backwards through the list without exposing the nodes.
* **Built-In Sorting:** `selectionSort` sorts lists of `char`, `int`, `float` or `double` elements in ascending order.
* **Safe Error Handling:** Every function returns a `ListStatus` code (or `nullptr` / `-1` where documented) instead of crashing on bad input.
* **Manual Memory Management:** Nodes and lists use `new (nothrow)` / `delete`, and element data uses `malloc` / `free`.

## Files Included

* `list.h` — Public function declarations (each documented with purpose, parameters, return values and error cases), the opaque `dlist` and `ListIterator` types, and the `ListStatus` codes.
* `list.cpp` — The doubly linked list implementation, node memory management, sorting and iterator code.

## Status Codes

| Code | Meaning |
|---|---|
| `LIST_SUCCESS` | The operation worked |
| `LIST_ERROR_NULL` | A null pointer was passed (`selectionSort` also returns this for an invalid type or a type whose size doesn't match the list's element size) |
| `LIST_ERROR_INVALID_POSITION` | The position is out of range |
| `LIST_ERROR_ALLOCATION` | Memory could not be allocated |
| `LIST_ERROR_NOT_FOUND` | The list is empty, the value isn't in the list, or the iterator has no current element |
| `LIST_END` | The iterator is already on the first or last element |

## Functions

### Create and Destroy
* `createList(int elemSize)` — Creates an empty list that stores elements of `elemSize` bytes (for example `sizeof(int)`). Returns `nullptr` if `elemSize <= 0` or memory can't be allocated.
* `clearList(dlist* list)` — Removes every element and frees its data. The empty list can still be used.
* `destroyList(dlist*& list)` — Clears the list, frees it and sets your pointer to `nullptr`.

### Add Items
* `insertHead(dlist* list, const void* data)` — Adds a copy of the data at the front (position `1`).
* `insertTail(dlist* list, const void* data)` — Adds a copy of the data at the end.
* `insertAt(dlist* list, const void* data, int position)` — Inserts a copy at any valid position (`1` to `size + 1`).

### Remove Items
* `deleteHead(dlist* list)` — Removes the first element and frees its data.
* `deleteTail(dlist* list)` — Removes the last element and frees its data.
* `deleteAt(dlist* list, int position)` — Removes the element at a valid position (`1` to `size`).
* `deleteValue(dlist* list, const void* data)` — Removes the first element whose contents match `data`, compared byte by byte.

### Other Operations
* `reverseList(dlist* list)` — Reverses the list in place by relinking the nodes (no new nodes are created). An empty or one-element list is left as is and returns `LIST_SUCCESS`.
* `selectionSort(dlist* list, int type)` — Sorts the list in ascending order using selection sort. `type` tells the list how to compare the elements: `1` = `char`, `2` = `int`, `3` = `float`, `4` = `double`. Returns `LIST_ERROR_NULL` if `list` is null, if `type` is not `1` to `4`, or if the size of that type doesn't match the list's element size. An empty or one-element list is left as is and returns `LIST_SUCCESS`.
* `getSize(const dlist* list)` — Returns the number of elements, or `-1` if `list` is `nullptr`.

### Iterator
* `createIterator(dlist* list)` — Creates an iterator for the list. It has no current element until you call `iteratorBegin` or `iteratorEnd`.
* `iteratorBegin(ListIterator* iterator)` — Moves to the first element.
* `iteratorEnd(ListIterator* iterator)` — Moves to the last element.
* `iteratorHasNext(const ListIterator* iterator)` — `true` if there is an element after the current one.
* `iteratorHasPrev(const ListIterator* iterator)` — `true` if there is an element before the current one.
* `iteratorNext(ListIterator* iterator)` — Moves forward one element. Returns `LIST_END` (and doesn't move) if already on the last element.
* `iteratorPrev(ListIterator* iterator)` — Moves back one element. Returns `LIST_END` (and doesn't move) if already on the first element.
* `iteratorValue(const ListIterator* iterator)` — Returns a pointer to the current element's data, or `nullptr` if there is none.
* `destroyIterator(ListIterator*& iterator)` — Frees the iterator and sets your pointer to `nullptr`.

## Things to Know

* The list stores copies. Your original variable can go out of scope or change after inserting, and the list is not affected.
* `iteratorValue` points at the list's own copy. It stays valid only until that element is deleted.
* Iterators and deletion. The list does not track its iterators. If you delete the element an iterator is on, that iterator is left dangling, so move it or destroy it first. Destroy all iterators before calling `destroyList`.
* `deleteValue` compares every byte of the element. For structs, make sure unused bytes are the same each time (for example, give fields default values so the struct starts zero-filled).
* Check the iterator on empty lists. `iteratorValue` returns `nullptr` when there is no current element, so check `getSize` or the return value before using it.
* `selectionSort` swaps the data between nodes instead of relinking the nodes. Iterators stay valid after a sort, but they stay on the same *position*, so the element they point at changes. A pointer you got from `iteratorValue` before sorting follows its data to a new position.
* `selectionSort` only compares `char`, `int`, `float` and `double`. To sort structs (like songs), copy them out, sort them yourself and insert them back.
* Not implemented yet: searching.
