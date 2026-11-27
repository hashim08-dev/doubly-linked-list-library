#include "list.h"
#include <new>
using namespace std;

typedef struct Node {
	void* data = nullptr;
	Node* next = nullptr;
	Node* prev = nullptr;
};

typedef struct DoublyList {
	Node* head = nullptr;
	Node* tail = nullptr;
	int size = 0;
} dlist;

typedef struct song {
	char name[30];
	char artist[30];
	int duration;
};

int getSize(const dlist* list) {
	if (list == nullptr) return -1;
	return list->size;
}

dlist* createList() {
	return new (nothrow) dlist;
}

ListStatus insertHead(dlist* list, const void* data) {
	if (list == nullptr || data == nullptr) return LIST_ERROR_NULL;
	Node* newNode = new (nothrow) Node;
	if (newNode == nullptr) return LIST_ERROR_ALLOCATION;
	newNode->data = (void*)data;
	if (list->size == 0) {
		list->tail = list->head = newNode;
		list->tail->next = list->head->prev = nullptr;
		list->size++;
		return LIST_SUCCESS;
	}
	newNode->next = list->head;
	newNode->prev = nullptr;
	list->head->prev = newNode;
	list->head = newNode;
	list->size++;
	return LIST_SUCCESS;
}

ListStatus insertTail(dlist* list, const void* data) {
	if (list == nullptr || data == nullptr) return LIST_ERROR_NULL;
	Node* newNode = new (nothrow) Node;
	if (newNode == nullptr) return LIST_ERROR_ALLOCATION;
	newNode->data = (void*)data;
	if (list->size == 0) {
		list->tail = list->head = newNode;
		list->tail->next = list->head->prev = nullptr;
		list->size++;
		return LIST_SUCCESS;
	}
	newNode->prev = list->tail;
	newNode->next = nullptr;
	list->tail->next = newNode;
	list->tail = newNode;
	list->size++;
	return LIST_SUCCESS;
}

ListStatus insertAt(dlist* list, int position, const void* data) {
	if (list == nullptr || data == nullptr) return LIST_ERROR_NULL;
	if (position < 1 || position > list->size + 1) return LIST_ERROR_INVALID_POSITION;
	if (list->size == 0 || position == 1) return insertHead(list, data);
	if (position == list->size + 1) return insertTail(list, data);
	Node* newNode = new (nothrow) Node;
	if (newNode == nullptr) return LIST_ERROR_ALLOCATION;
	newNode->data = (void*)data;
	Node* prev, * current;
	current = list->head;
	prev = nullptr;
	for (int i = 2; i <= position; i++) {
		prev = current;
		current = current->next;
		if (i == position) {
			current->prev = newNode;
			prev->next = newNode;
			newNode->prev = prev;
			newNode->next = current;
		}
	}
	list->size++;
	return LIST_SUCCESS;
}

ListStatus deleteHead(dlist* list) {
	if (list == nullptr || list->size == 0) return LIST_ERROR_NULL;
	if (list->size == 1) {
		delete list->head;
		list->head = list->tail = nullptr;
	}
	else {
		Node* temp = list->head;
		list->head = list->head->next;
		list->head->prev = nullptr;
		delete temp;
	}
	list->size--;
	return LIST_SUCCESS;
}

ListStatus deleteTail(dlist* list) {
	if (list == nullptr || list->size == 0) return LIST_ERROR_NULL;
	if (list->size == 1) {
		delete list->tail;
		list->tail = list->head = nullptr;
	}
	else {
		Node* temp = list->tail;
		list->tail = list->tail->prev;
		list->tail->next = nullptr;
		delete temp;
		temp = nullptr;
	}
	list->size--;
	return LIST_SUCCESS;
}

ListStatus deleteAt(dlist* list, int position) {
	if (list == nullptr || list->size == 0) return LIST_ERROR_NULL;
	if (position < 1 || position > list->size) return LIST_ERROR_INVALID_POSITION;
	if (list->size == 0 || position == 1) return deleteHead(list);
	if (position == list->size) return deleteTail(list);
	Node* prev, * current;
	current = list->head;
	prev = nullptr;
	for (int i = 2; i <= position; i++) {
		prev = current;
		current = current->next;
		if (i == position) {
			prev->next = current->next;
			current->next->prev = prev;
		}
	}
	delete current;
	current = nullptr;
	list->size--;
	return LIST_SUCCESS;
}

ListStatus clearList(dlist* list) {
	if (list == nullptr) return LIST_ERROR_NULL;
	while (list->size != 0) {
		deleteHead(list);
	}
	return LIST_SUCCESS;
}

ListStatus destroyList(dlist* list) {
	if (list == nullptr) return LIST_ERROR_NULL;
	clearList(list);
	delete list;
	list = nullptr;
	return LIST_SUCCESS;
}

