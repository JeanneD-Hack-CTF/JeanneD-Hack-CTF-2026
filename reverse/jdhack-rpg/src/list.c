#include "list.h"

#include <stdio.h>
#include <stdlib.h>

#include "utils.h"

typedef struct Node {
  void *data;         // Data stored in the node
  struct Node *next;  // Pointer to the next node
} Node;

struct LinkedList {
  Node *head;     // Pointer to the head of the list
  size_t length;  // Number of nodes in the list
};

struct ListIterator {
  LinkedList *list;
  Node *curr;
};

// Function to create a new linked list
LinkedList *create_list() {
  LinkedList *list = malloc(sizeof(LinkedList));
  if (list == NULL) {
    return NULL;
  }
  list->head = NULL;
  list->length = 0;
  return list;
}

// Function to create a new node
Node *create_node(void *data) {
  Node *new_node = malloc(sizeof(Node));
  if (new_node == NULL) {
    return NULL;
  }
  new_node->data = data;
  new_node->next = NULL;
  return new_node;
}

// Function to add a node to the end of the list
void list_add(LinkedList *list, void *data) {
  if (list == NULL) {
    return;
  }
  Node *new_node = create_node(data);
  if (new_node == NULL) {
    return;
  }
  if (list->head == NULL) {
    list->head =
        new_node;  // If the list is empty, set the new node as the head
  } else {
    Node *current = list->head;
    while (current->next != NULL) {
      current = current->next;  // Traverse to the end of the list
    }
    current->next = new_node;  // Link the new node at the end
  }
  list->length++;
}

// Get the nth element if exists, return NULL otherwise
void *list_get(LinkedList *list, size_t index) {
  if (list == NULL || list->head == NULL || index >= list->length) {
    return NULL;
  }
  Node *current = list->head;
  for (size_t i = 0; i < index; ++i) {
    current = current->next;
  }
  return current->data;
}

// Function to remove a node by value
void list_remove(LinkedList *list, void *data) {
  // If the list is empty, do nothing
  if (list == NULL || list->head == NULL) return;

  Node *current = list->head;
  Node *previous = NULL;

  while (current != NULL) {
    if (current->data == data) {
      if (previous == NULL) {
        list->head = current->next;  // Remove the head node
      } else {
        previous->next = current->next;  // Bypass the current node
      }
      free(current);   // Free the memory of the removed node
      list->length--;  // Decrement the length of the list
      return;
    }
    previous = current;
    current = current->next;
  }
}

// Function to search for a node by value
void *list_search(LinkedList *list, void *data,
                  int (*compare)(void *, void *)) {
  if (list == NULL) {
    return NULL;
  }
  Node *current = list->head;
  while (current != NULL) {
    if (compare(current->data, data) == 0) {
      return current->data;  // Return the node if found
    }
    current = current->next;
  }
  return NULL;  // Return NULL if not found
}

static Node *find_min(Node *node, int (*compare)(void *, void *)) {
  Node *min = node;
  while (node != NULL) {
    // Check if the current node is less than our previous min
    if (compare(node->data, min->data) < 0) {
      min = node;
    }
    node = node->next;
  }
  return min;
}

void list_sort(LinkedList *list, int (*compare)(void *, void *)) {
  // Inefficient Min sort algorithm
  if (list == NULL || list->head == NULL) {
    return;
  }
  Node *current = list->head;
  while (current != NULL) {
    // Find the minimum from the current position
    Node *min = find_min(current, compare);
    if (min != current) {
      void *swap = current->data;
      current->data = min->data;
      min->data = swap;
    }
    current = current->next;
  }
}

// Function to get the count of nodes in the list
size_t list_length(LinkedList *list) { return list != NULL ? list->length : 0; }

// Function to display the list
void list_display(LinkedList *list) {
  if (list == NULL) {
    return;
  }
  Node *current = list->head;
  while (current != NULL) {
    printf("%p -> ", current->data);
    current = current->next;
  }
  printf("NULL\n");
}

// Function to apply a given function to each element of the list
void list_map(LinkedList *list, void *(*transform)(void *)) {
  if (list == NULL) {
    return;
  }
  for (Node *current = list->head; current != NULL; current = current->next) {
    // Apply the function to the current node's data
    current->data = transform(current->data);
  }
}

// Function to free the entire list
void list_dispose(LinkedList *list) {
  if (list == NULL) {
    return;
  }
  Node *current = list->head;
  Node *next_node;

  while (current != NULL) {
    next_node = current->next;
    free(current);
    current = next_node;
  }
  free(list);  // Free the list structure itself
}

ListIterator *create_list_iterator(LinkedList *l) {
  ListIterator *iter = malloc(sizeof(*iter));
  if (iter != NULL) {
    iter->list = l;
    iter->curr = l->head;
  }
  return iter;
}

bool iterator_has_next(ListIterator *iter) {
  return iter == NULL ? false : iter->curr != NULL;
}

void *iterator_next(ListIterator *iter) {
  void *value = NULL;
  if (iter != NULL && iter->curr) {
    value = iter->curr->data;
    iter->curr = iter->curr->next;
  }
  return value;
}

void iterator_dispose(ListIterator *iter) {
  if (iter != NULL) {
    free(iter);
  }
}
