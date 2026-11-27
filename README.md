# Doubly Linked List Library (`dlist`)

A beginner-friendly, C-style doubly linked list written from scratch in C++. It uses `void*` pointers so it can store any kind of data, with 1-based indexing and manual memory management.

## Features

* **Works With Any Data Type:** Uses `void*` pointers so you can store integers, strings, or custom structs.
* **1-Based Indexing:** Positions start at `1` instead of `0`, making list operations easy to follow.
* **Safe Error Handling:** Returns clear `ListStatus` codes (`LIST_SUCCESS`, `LIST_ERROR_NULL`, `LIST_ERROR_ALLOCATION`, `LIST_ERROR_INVALID_POSITION`) instead of crashing on bad inputs.
* **Manual Memory Management:** Allocates nodes with `new (nothrow)` and cleans them up safely with `delete`.

## Files Included

* `list.h` — Public function declarations, opaque `dlist` type, and `ListStatus` error codes.
* `list.cpp` — Doubly linked list implementation and node memory management.
* `main.cpp` — Driver file for testing list operations.

## Functions Currently Implemented

* **Add Items:**
  * `insertHead(dlist* list, const void* data)` — Adds an item to the front of the list (position `1`).
  * `insertTail(dlist* list, const void* data)` — Adds an item to the end of the list.
  * `insertAt(dlist* list, int position, const void* data)` — Inserts an item at any valid 1-based position (`1` to `size + 1`).
* **Remove Items:**
  * `deleteHead(dlist* list)` — Removes and frees the first node.
  * `deleteTail(dlist* list)` — Removes and frees the last node.
  * `deleteAt(dlist* list, int position)` — Removes and frees the node at any valid 1-based position (`1` to `size`).
* **List Info:**
  * `getSize(const dlist* list)` — Returns the total number of items in the list (or `-1` if `list` is `nullptr`).
