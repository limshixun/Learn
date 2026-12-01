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

void recursively_print(Node *node) {
  if (node->next) {
    printf("(%d)--", node->value);
    recursively_print(node->next);
    return;
  }
  printf("(%d)", node->value);
}

void print_list(LinkedList *list) {
  if (!list) {
    printf("Null linked list pointer\n");
    return;
  }
  if (!list->head) {
    printf("No nodes in linked list\n");
    return;
  }
  recursively_print(list->head);
}

void push_front(LinkedList *list, int value) {
  if (!list)
    return;
  // Allocate memory for new node
  Node *new_head = malloc(sizeof(Node));
  // Check if allocation success
  if (!new_head) {
    printf("Failed to malloc new head\n");
    return;
  }
  // Set new head's values
  new_head->value = value;
  new_head->prev = NULL;
  // If the linked list has pre-existing nodes
  if (list->size > 0) {
    new_head->next = list->head;
    list->head->prev = new_head;
  }
  // There is no node in the list
  else {
    new_head->next = NULL;
    list->tail = new_head;
  }
  // Update linked list's head and size
  list->head = new_head;
  list->size++;
}

int main() {
  LinkedList numbers = create_linked_list();
  for (int i = 0; i < 4; i++) {
    push_front(&numbers, i);
  }
  print_list(&numbers);
  free_list(&numbers);
  return 0;
}
