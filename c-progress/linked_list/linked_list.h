#include <stddef.h>

#ifndef LINKED_LIST
#define LINKED_LIST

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

LinkedList create_linked_list();
void free_list(LinkedList *list);

void push_front(LinkedList *list, int value);
void push_end(LinkedList *list, int value);
void insert_at(LinkedList *list, size_t index, int value);

void pop_list(LinkedList *list);
void remove_at(LinkedList *list, size_t index);

Node *get_node(LinkedList *list, size_t index);
void reverse(LinkedList *list);
void print_list(LinkedList *list);

#endif
