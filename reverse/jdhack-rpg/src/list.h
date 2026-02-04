#ifndef LIST__H
#define LIST__H

#ifdef __cplusplus
extern "C" {
#endif

#include <stdbool.h>
#include <stddef.h>

#include "api.h"

// Define the structure for the linked list
typedef struct LinkedList LinkedList;

// Define the structure of an iterator
typedef struct ListIterator ListIterator;

// Function to create a new linked list
API LinkedList *create_list();
// Function to add a node to the end of the list
API void list_add(LinkedList *list, void *data);
// Get the nth element if exists, return NULL otherwise
API void *list_get(LinkedList *list, size_t index);
// Function to get the count of nodes in the list
API size_t list_length(LinkedList *list);
// Function to remove a node by value
API void list_remove(LinkedList *list, void *data);
// Function to search for a node by value
API void *list_search(LinkedList *list, void *data,
                      int (*compare)(void *, void *));
// FUnction to sort a linked list
API void list_sort(LinkedList *list, int (*compare)(void *, void *));
// Function to display the list
API void list_display(LinkedList *list);
// Function to apply a transformation function to each element in the list
API void list_map(LinkedList *list, void *(*transform)(void *));
// Function to free the entire list
API void list_dispose(LinkedList *list);

API ListIterator *create_list_iterator(LinkedList *l);
API bool iterator_has_next(ListIterator *iter);
API void *iterator_next(ListIterator *iter);
API void iterator_dispose(ListIterator *iter);

#ifdef __cplusplus
}
#endif

#endif  // !LIST__H
