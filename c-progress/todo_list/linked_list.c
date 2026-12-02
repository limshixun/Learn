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
  printf("(%d)\n", node->value);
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

void pop_list(LinkedList *list) {
  // If no list
  if (!list || list->size == 0) {
    return;
  }
  Node *new_tail = list->tail->prev;
  // If the tail's previous node (new_tail) is not null / When size > 1
  if (new_tail) {
    new_tail->next = NULL;
  } else {
    // Clean up head pointer if size = 1 and tail == head
    list->head = NULL;
  }
  // Free old tail
  free(list->tail);
  // Asign new tail
  list->tail = new_tail;
  list->size--;
}

Node *get_node(LinkedList *list, size_t index) {
  if (!list || list->size == 0 || index == 0 || index > list->size) {
    return NULL;
  }
  // Larger diff = closer to head
  int diff = list->size - index;
  Node *current_node = diff > (list->size / 2) ? list->head : list->tail;
  int increment = diff > (list->size / 2) ? +1 : -1;
  size_t counter = diff > (list->size / 2) ? 1 : list->size;

  while (index != counter) {
    if (increment < 0) {
      current_node = current_node->prev;
    } else {
      current_node = current_node->next;
    }
    counter += increment;
  }
  return current_node;
}

void insert_at(LinkedList *list, int index, int value) {
  if (!list || index > list->size || index == 0) {
    return;
  }

  Node *new_node = malloc(sizeof(Node));
  if (!new_node) {
    printf("Failed to malloc new_node in insert_at");
    return;
  }
  // Get node at (index)
  Node *node_after = get_node(list, index);
  // Get node (before index)
  Node *node_before = node_after->prev;
  // Assign new node as prev of (index)
  // Assign new node as next of node (before index)
  // Assign new_node's next and prev
}

int main() {
  LinkedList numbers = create_linked_list();
  for (int i = 1; i <= 4; i++) {
    push_front(&numbers, i);
  }
  print_list(&numbers);
  printf("%d is at position %d\n", get_node(&numbers, 2)->value, 2);
  for (int i = 0; i < 4; i++) {
    pop_list(&numbers);
    print_list(&numbers);
  }
  printf("Head: %p | Tail: %p | Size: %zu", numbers.head, numbers.tail,
         numbers.size);

  free_list(&numbers);
  return 0;
}
