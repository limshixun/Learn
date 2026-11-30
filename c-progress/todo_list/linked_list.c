#include <stdio.h>
#include <stdlib.h>

typedef struct Node {
  int value;
  struct Node *prev;
  struct Node *next;
} Node;

typedef struct LinkedList {
  Node *head;
  Node *tail;
  size_t size;
} LinkedList;

LinkedList create_linked_list() {
  LinkedList linked_list;
  linked_list.size = 0;
  linked_list.head = NULL;
  linked_list.tail = NULL;
  return linked_list;
};

void free_list(LinkedList *list) {
  if (!list || !list->head) {
    list->size = 0;
    list->tail = NULL;
    return;
  }

  while (list->size > 0) {
    // Define new head
    Node *new_head = list->head->next;
    // Free old head node
    free(list->head);
    // Set new head
    list->head = new_head;
    // If freed all nodes
    if (new_head == NULL) {
      list->tail = NULL;
    } else {
      // Set new current head's prev to NULL
      list->head->prev = NULL;
    }
    // Reduce list size
    list->size--;
  }
};

int main() { return 0; }
