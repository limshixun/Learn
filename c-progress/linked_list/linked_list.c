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

void push_end(LinkedList *list, int value) {
  if (!list) {
    return;
  }
  Node *new_node = malloc(sizeof(Node));
  if (!new_node) {
    printf("failed to malloc new node");
    return;
  }

  // If no pre-existing nodes
  if (!list->tail) {
    list->head = new_node;
    new_node->prev = NULL;
  } else {
    list->tail->next = new_node;
    new_node->prev = list->tail;
  }
  list->tail = new_node;
  new_node->next = NULL;
  new_node->value = value;
  list->size++;
}

void insert_at(LinkedList *list, size_t index, int value) {
  // Invalid list / index
  if (!list || index == 0) {
    return;
  }
  if (index > list->size + 1) {
    return;
  }
  // Push to front
  if (list->size == 0 && index == 1) {
    push_front(list, value);
    return;
  }
  // Push to end
  if (index == list->size + 1) {
    push_end(list, value);
    return;
  }

  Node *new_node = malloc(sizeof(Node));
  if (!new_node) {
    printf("Failed to malloc new_node in insert_at");
    return;
  }

  // Get node at (index)
  Node *node_after = get_node(list, index);
  if (!node_after) {
    free(new_node);
    return;
  }
  // Get node (before index)
  Node *node_before = node_after->prev;

  if (!node_before) {
    new_node->prev = NULL;
    list->head = new_node;
  } else {
    node_before->next = new_node;
    new_node->prev = node_before;
  }
  node_after->prev = new_node;
  new_node->next = node_after;
  new_node->value = value;
  list->size++;
}

void remove_at(LinkedList *list, size_t index) {
  if (!list || index == 0) {
    return;
  }
  if (index > list->size) {
    return;
  }

  Node *node = get_node(list, index);
  if (!node) {
    return;
  }
  if (!node->prev && !node->next) {
    pop_list(list);
    return;
  }
  if (node->prev) {
    // make prev's next the current next
    node->prev->next = node->next;
  } else {
    list->head = node->next;
  }
  if (node->next) {
    // make next's prev the current prev
    node->next->prev = node->prev;
  } else {
    list->tail = node->prev;
  }
  free(node);
  node = NULL;
  list->size--;
}

void reverse(LinkedList *list) {
  if (!list || list->size <= 0) {
    return;
  }
  Node *cur_node = list->head;

  while (cur_node != NULL) {
    Node *temp = cur_node->prev;
    cur_node->prev = cur_node->next;
    cur_node->next = temp;
    cur_node = cur_node->prev;
  }
  Node *old_head = list->head;
  list->head = list->tail;
  list->tail = old_head;
}

int main() {
  LinkedList numbers = create_linked_list();
  for (int i = 1; i <= 4; i++) {
    push_front(&numbers, i);
  }
  print_list(&numbers);
  reverse(&numbers);
  print_list(&numbers);
  printf("%d is at position %d\n", get_node(&numbers, 2)->value, 2);
  insert_at(&numbers, 5, 99);
  print_list(&numbers);
  for (int i = 0; i < 4; i++) {
    pop_list(&numbers);
    print_list(&numbers);
  }
  printf("Head: %p | Tail: %p | Size: %zu", numbers.head, numbers.tail,
         numbers.size);

  free_list(&numbers);
  return 0;
}
