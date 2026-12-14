#include "list.h"
#include <new>
#include <cstdlib>
using namespace std;

struct Node {
    void* data = nullptr;
    Node* next = nullptr;
    Node* prev = nullptr;
};

struct DoublyList {
    Node* head = nullptr;
    Node* tail = nullptr;
    int size = 0;
    int elemSize = 0; //size in bytes of one element
};

struct ListIterator {
    dlist* list = nullptr;
    Node* current = nullptr;
};

static Node* makeNode(const dlist* list, const void* data) {
    Node* newNode = new (nothrow) Node;
    if (newNode == nullptr) return nullptr;
    newNode->data = malloc(list->elemSize);
    if (newNode->data == nullptr) {
        delete newNode;
        return nullptr;
    }
    char* to = (char*)newNode->data;
    const char* from = (const char*)data;
    for (int i = 0; i < list->elemSize; i++) {
        to[i] = from[i];
    }
    return newNode;
}

static void freeNode(Node* node) {
    free(node->data);
    delete node;
}

int getSize(const dlist* list) {
    if (list == nullptr) return -1;
    return list->size;
}

dlist* createList(int elemSize) {
    if (elemSize <= 0) return nullptr;
    dlist* list = new (nothrow) dlist;
    if (list == nullptr) return nullptr;
    list->elemSize = elemSize;
    return list;
}

ListStatus insertHead(dlist* list, const void* data) {
    if (list == nullptr || data == nullptr) return LIST_ERROR_NULL;
    Node* newNode = makeNode(list, data);
    if (newNode == nullptr) return LIST_ERROR_ALLOCATION;
    if (list->size == 0) {
        list->head = list->tail = newNode;
    }
    else {
        newNode->next = list->head;
        list->head->prev = newNode;
        list->head = newNode;
    }
    list->size++;
    return LIST_SUCCESS;
}

ListStatus insertTail(dlist* list, const void* data) {
    if (list == nullptr || data == nullptr) return LIST_ERROR_NULL;
    Node* newNode = makeNode(list, data);
    if (newNode == nullptr) return LIST_ERROR_ALLOCATION;
    if (list->size == 0) {
        list->head = list->tail = newNode;
    }
    else {
        newNode->prev = list->tail;
        list->tail->next = newNode;
        list->tail = newNode;
    }
    list->size++;
    return LIST_SUCCESS;
}

ListStatus insertAt(dlist* list, const void* data, int position) {
    if (list == nullptr || data == nullptr) return LIST_ERROR_NULL;
    if (position < 1 || position > list->size + 1) return LIST_ERROR_INVALID_POSITION;
    if (position == 1) return insertHead(list, data);
    if (position == list->size + 1) return insertTail(list, data);
    Node* newNode = makeNode(list, data);
    if (newNode == nullptr) return LIST_ERROR_ALLOCATION;
    Node* current = list->head;
    for (int i = 1; i < position; i++) {
        current = current->next;
    }
    newNode->prev = current->prev;
    newNode->next = current;
    current->prev->next = newNode;
    current->prev = newNode;
    list->size++;
    return LIST_SUCCESS;
}

ListStatus deleteHead(dlist* list) {
    if (list == nullptr) return LIST_ERROR_NULL;
    if (list->size == 0) return LIST_ERROR_NOT_FOUND;
    Node* temp = list->head;
    if (list->size == 1) {
        list->head = list->tail = nullptr;
    }
    else {
        list->head = list->head->next;
        list->head->prev = nullptr;
    }
    freeNode(temp);
    list->size--;
    return LIST_SUCCESS;
}

ListStatus deleteTail(dlist* list) {
    if (list == nullptr) return LIST_ERROR_NULL;
    if (list->size == 0) return LIST_ERROR_NOT_FOUND;
    Node* temp = list->tail;
    if (list->size == 1) {
        list->head = list->tail = nullptr;
    }
    else {
        list->tail = list->tail->prev;
        list->tail->next = nullptr;
    }
    freeNode(temp);
    list->size--;
    return LIST_SUCCESS;
}

ListStatus deleteAt(dlist* list, int position) {
    if (list == nullptr) return LIST_ERROR_NULL;
    if (list->size == 0) return LIST_ERROR_NOT_FOUND;
    if (position < 1 || position > list->size) return LIST_ERROR_INVALID_POSITION;
    if (position == 1) return deleteHead(list);
    if (position == list->size) return deleteTail(list);
    Node* current = list->head;
    for (int i = 1; i < position; i++) {
        current = current->next;
    }
    current->prev->next = current->next;
    current->next->prev = current->prev;
    freeNode(current);
    list->size--;
    return LIST_SUCCESS;
}

ListStatus deleteValue(dlist* list, const void* data) {
    if (list == nullptr || data == nullptr) return LIST_ERROR_NULL;
    if (list->size == 0) return LIST_ERROR_NOT_FOUND;
    Node* current = list->head;
    int position = 1;
    while (current != nullptr) {
        const char* a = (const char*)current->data;
        const char* b = (const char*)data;
        bool same = 1;
        for (int i = 0; i < list->elemSize && same; i++) {
            if (a[i] != b[i]) same = 0;
        }
        if (same) return deleteAt(list, position);
        current = current->next;
        position++;
    }
    return LIST_ERROR_NOT_FOUND;
}

ListStatus clearList(dlist* list) {
    if (list == nullptr) return LIST_ERROR_NULL;
    while (list->size > 0) {
        deleteHead(list);
    }
    return LIST_SUCCESS;
}

ListStatus destroyList(dlist*& list) {
    if (list == nullptr) return LIST_ERROR_NULL;
    clearList(list);
    delete list;
    list = nullptr;
    return LIST_SUCCESS;
}

ListStatus reverseList(dlist* list) {
    if (list == nullptr) return LIST_ERROR_NULL;
    if (list->size <= 1) return LIST_SUCCESS;
    Node* current = list->head;
    Node* temp = nullptr;
    while (current != nullptr) {
        temp = current->next;
        current->next = current->prev;
        current->prev = temp;
        current = temp;
    }
    temp = list->head;
    list->head = list->tail;
    list->tail = temp;
    return LIST_SUCCESS;
}

static int typeSize(int type) {
    switch (type) {
    case 1:  return sizeof(char);
    case 2:  return sizeof(int);
    case 3:  return sizeof(float);
    case 4:  return sizeof(double);
    default: return 0;
    }
}

static int compareData(const void* a, const void* b, int type) {
    switch (type) {
    case 1: {
        char x = *(const char*)a, y = *(const char*)b;
        return (x > y) - (x < y);
    }
    case 2: {
        int x = *(const int*)a, y = *(const int*)b;
        return (x > y) - (x < y);
    }
    case 3: {
        float x = *(const float*)a, y = *(const float*)b;
        return (x > y) - (x < y);
    }
    case 4: {
        double x = *(const double*)a, y = *(const double*)b;
        return (x > y) - (x < y);
    }
    }
    return 0;
}

ListStatus selectionSort(dlist* list, int type) {
    if (list == nullptr) return LIST_ERROR_NULL;
    if (typeSize(type) == 0 || typeSize(type) != list->elemSize) return LIST_ERROR_NULL;
    if (list->size <= 1) return LIST_SUCCESS;
    for (Node* i = list->head; i->next != nullptr; i = i->next) {
        Node* smallest = i;
        for (Node* j = i->next; j != nullptr; j = j->next) {
            if (compareData(j->data, smallest->data, type) < 0) {
                smallest = j;
            }
        }
        if (smallest != i) {
            void* temp = i->data;
            i->data = smallest->data;
            smallest->data = temp;
        }
    }
    return LIST_SUCCESS;
}

ListIterator* createIterator(dlist* list) {
    if (list == nullptr) return nullptr;
    ListIterator* iterator = new (nothrow) ListIterator;
    if (iterator == nullptr) return nullptr;
    iterator->list = list;
    iterator->current = nullptr;
    return iterator;
}

ListStatus iteratorBegin(ListIterator* iterator) {
    if (iterator == nullptr || iterator->list == nullptr) return LIST_ERROR_NULL;
    iterator->current = iterator->list->head;
    return LIST_SUCCESS;
}

ListStatus iteratorEnd(ListIterator* iterator) {
    if (iterator == nullptr || iterator->list == nullptr) return LIST_ERROR_NULL;
    iterator->current = iterator->list->tail;
    return LIST_SUCCESS;
}

bool iteratorHasNext(const ListIterator* iterator) {
    if (iterator == nullptr || iterator->list == nullptr || iterator->current == nullptr) return 0;
    return iterator->current->next != nullptr;
}

bool iteratorHasPrev(const ListIterator* iterator) {
    if (iterator == nullptr || iterator->list == nullptr || iterator->current == nullptr) return 0;
    return iterator->current->prev != nullptr;
}

ListStatus iteratorNext(ListIterator* iterator) {
    if (iterator == nullptr || iterator->list == nullptr) return LIST_ERROR_NULL;
    if (iterator->current == nullptr) return LIST_ERROR_NOT_FOUND;
    if (iteratorHasNext(iterator)) {
        iterator->current = iterator->current->next;
        return LIST_SUCCESS;
    }
    return LIST_END;
}

ListStatus iteratorPrev(ListIterator* iterator) {
    if (iterator == nullptr || iterator->list == nullptr) return LIST_ERROR_NULL;
    if (iterator->current == nullptr) return LIST_ERROR_NOT_FOUND;
    if (iteratorHasPrev(iterator)) {
        iterator->current = iterator->current->prev;
        return LIST_SUCCESS;
    }
    return LIST_END;
}

const void* iteratorValue(const ListIterator* iterator) {
    if (iterator == nullptr || iterator->current == nullptr || iterator->list == nullptr) return nullptr;
    return iterator->current->data;
}

ListStatus destroyIterator(ListIterator*& iterator) {
    if (iterator == nullptr) return LIST_ERROR_NULL;
    delete iterator;
    iterator = nullptr;
    return LIST_SUCCESS;
}
