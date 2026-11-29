#pragma once

typedef struct DoublyList dlist;

struct ListIterator;

enum ListStatus {
    LIST_SUCCESS, 
    LIST_ERROR_NULL, 
    LIST_ERROR_INVALID_POSITION, 
    LIST_ERROR_ALLOCATION, 
    LIST_ERROR_NOT_FOUND, 
    LIST_END 
};


dlist* createList(int elemSize);


ListStatus insertHead(dlist* list, const void* data);


ListStatus insertTail(dlist* list, const void* data);


ListStatus insertAt(dlist* list, const void* data, int position);


ListStatus deleteHead(dlist* list);


ListStatus deleteTail(dlist* list);


ListStatus deleteAt(dlist* list, int position);


ListStatus deleteValue(dlist* list, const void* data);


ListStatus clearList(dlist* list);


ListStatus destroyList(dlist*& list);


ListStatus reverseList(dlist* list);


int getSize(const dlist* list);


ListIterator* createIterator(dlist* list);


ListStatus iteratorBegin(ListIterator* iterator);


ListStatus iteratorEnd(ListIterator* iterator);


bool iteratorHasNext(const ListIterator* iterator);


bool iteratorHasPrev(const ListIterator* iterator);


ListStatus iteratorNext(ListIterator* iterator);


ListStatus iteratorPrev(ListIterator* iterator);


const void* iteratorValue(const ListIterator* iterator);


ListStatus destroyIterator(ListIterator*& iterator);