#pragma once

typedef struct DoublyList dlist;

struct ListIterator;

enum ListStatus {
    LIST_SUCCESS, //returned on successfull list operation
    LIST_ERROR_NULL, //returned when a null pointer is passed
    LIST_ERROR_INVALID_POSITION, //returned when an invalid position is passed
    LIST_ERROR_ALLOCATION, //returned when memory can't be allocated
    LIST_ERROR_NOT_FOUND, //returned when value isn't found in list
    LIST_END //returned when end of list is reached (nullptr)
};

// purpose: creates a new empty list that stores elements of elemSize bytes
// parameters: elemSize (size in bytes of one element)
// return values: pointer to the new list
// error cases: returns nullptr if elemSize <= 0 or memory can't be allocated
dlist* createList(int elemSize);

// purpose: inserts a copy of the data at the head of the list
// parameters: the list to insert into, address of the data
// return values: LIST_SUCCESS
// error cases: LIST_ERROR_NULL if list or data is null
//              LIST_ERROR_ALLOCATION if memory can't be allocated
ListStatus insertHead(dlist* list, const void* data);

// purpose: inserts a copy of the data at the tail of the list
// parameters: the list to insert into, address of the data
// return values: LIST_SUCCESS
// error cases: LIST_ERROR_NULL if list or data is null
//              LIST_ERROR_ALLOCATION if memory can't be allocated
ListStatus insertTail(dlist* list, const void* data);

// purpose: inserts a copy of the data at the given position (1 is the head, size + 1 is the tail)
// parameters: the list to insert into, address of the data, position to insert at
//             position - where the new element should end up
// return values: LIST_SUCCESS
// error cases: LIST_ERROR_NULL if list or data is null,
//              LIST_ERROR_INVALID_POSITION if position is less than 1 or more than size + 1
//              LIST_ERROR_ALLOCATION if memory can't be allocated
ListStatus insertAt(dlist* list, const void* data, int position);

// purpose: removes the first element of the list and frees its data
// parameters: the list to delete from
// return values: LIST_SUCCESS
// error cases: LIST_ERROR_NULL if list is null
//              LIST_ERROR_NOT_FOUND if the list is empty
ListStatus deleteHead(dlist* list);

// purpose: removes the last element of the list and frees its data
// parameters: the list to delete from
// return values: LIST_SUCCESS
// error cases: LIST_ERROR_NULL if list is null
//              LIST_ERROR_NOT_FOUND if the list is empty
ListStatus deleteTail(dlist* list);

// purpose: removes the element at the given position and frees its data
// parameters: the list to delete from, position of the element (1 based)
// return values: LIST_SUCCESS
// error cases: LIST_ERROR_NULL if list is null
//              LIST_ERROR_NOT_FOUND if the list is empty
//              LIST_ERROR_INVALID_POSITION if position is less than 1 or more than size
ListStatus deleteAt(dlist* list, int position);

// purpose: removes the first element whose contents match data and frees its data
// parameters: the list to delete from, address of the value to look for
// return values: LIST_SUCCESS
// error cases: LIST_ERROR_NULL if list or data is null
//              LIST_ERROR_NOT_FOUND if the list is empty or data isn't in it
ListStatus deleteValue(dlist* list, const void* data);

// purpose: removes every element from the list and frees their data, the empty list can still be used
// parameters: the list to clear
// return values: LIST_SUCCESS
// error cases: LIST_ERROR_NULL if list is null
ListStatus clearList(dlist* list);

// purpose: removes every element, frees the list and sets the pointer to nullptr
// parameters: the list to destroy (passed by reference)
// return values: LIST_SUCCESS
// error cases: LIST_ERROR_NULL if list is null
ListStatus destroyList(dlist*& list);

// purpose: reverses the order of the list by relinking the nodes
// parameters: the list to reverse
// return values: LIST_SUCCESS (also when the list has 0 or 1 elements, nothing to do)
// error cases: LIST_ERROR_NULL if list is null
ListStatus reverseList(dlist* list);

// purpose: sorts the list in ascending order using selection sort
// parameters: the list to sort, type of the stored elements (1 = char, 2 = int, 3 = float, 4 = double)
// return values: LIST_SUCCESS (also when the list has 0 or 1 elements, nothing to do)
// error cases: LIST_ERROR_NULL if list is null, if type is not 1 to 4, or if the type's size doesn't match the list's element size
ListStatus selectionSort(dlist* list, int type);

// purpose: gets the number of elements in the list
// parameters: the list to check
// return values: the number of elements
// error cases: returns -1 if list is null
int getSize(const dlist* list);

// purpose: creates an iterator to go through the list without seeing the nodes (call iteratorBegin or iteratorEnd before using it)
// parameters: the list to iterate
// return values: pointer to the new iterator
// error cases: returns nullptr if list is null or memory can't be allocated
ListIterator* createIterator(dlist* list);

// purpose: moves the iterator to the first element
// parameters: the iterator to move
// return values: LIST_SUCCESS
// error cases: LIST_ERROR_NULL if iterator is null
ListStatus iteratorBegin(ListIterator* iterator);

// purpose: moves the iterator to the last element
// parameters: the iterator to move
// return values: LIST_SUCCESS
// error cases: LIST_ERROR_NULL if iterator is null
ListStatus iteratorEnd(ListIterator* iterator);

// purpose: checks if there is an element after the current one
// parameters: the iterator to check
// return values: true if there is a next element, false if not
// error cases: returns false if iterator is null or has no current element
bool iteratorHasNext(const ListIterator* iterator);

// purpose: checks if there is an element before the current one
// parameters: the iterator to check
// return values: true if there is a previous element, false if not
// error cases: returns false if iterator is null or has no current element
bool iteratorHasPrev(const ListIterator* iterator);

// purpose: moves the iterator forward by one element
// parameters: the iterator to move
// return values: LIST_SUCCESS if it moved
// error cases: LIST_ERROR_NULL if iterator is null
//              LIST_ERROR_NOT_FOUND if iterator has no current element
//              LIST_END if it is already on the last element (it doesn't move)
ListStatus iteratorNext(ListIterator* iterator);

// purpose: moves the iterator back by one element
// parameters: the iterator to move
// return values: LIST_SUCCESS if it moved
// error cases: LIST_ERROR_NULL if iterator is null
//              LIST_ERROR_NOT_FOUND if iterator has no current element
//              LIST_END if it is already on the first element (it doesn't move)
ListStatus iteratorPrev(ListIterator* iterator);

// purpose: gets the data stored in the current element
// parameters: the iterator to read from
// return values: pointer to the stored data
// error cases: returns nullptr if iterator is null or has no current element
const void* iteratorValue(const ListIterator* iterator);

// purpose: frees the iterator and sets the pointer to nullptr
// parameters: the iterator to destroy (passed by reference)
// return values: LIST_SUCCESS
// error cases: LIST_ERROR_NULL if iterator is null
ListStatus destroyIterator(ListIterator*& iterator);