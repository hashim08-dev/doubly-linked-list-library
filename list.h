typedef struct DoublyList dlist;

enum ListStatus {
    LIST_SUCCESS,
    LIST_ERROR_NULL,
    LIST_ERROR_INVALID_POSITION,
    LIST_ERROR_ALLOCATION,
    LIST_ERROR_NOT_FOUND,
    LIST_ERROR_INVALID_ARGUMENT,
    LIST_END
};

dlist* createList();
ListStatus insertHead(dlist* list, const void* data);
ListStatus insertTail(dlist* list, const void* data);
ListStatus insertAt(dlist* list, int position, const void* data);
ListStatus deleteHead(dlist* list);
ListStatus deleteTail(dlist* list);
ListStatus deleteAt(dlist* list, int position);
ListStatus clearList(dlist* list);
ListStatus destroyList(dlist* list);
int getSize(const dlist* list);