#include "linked_list.h"

#include <stdio.h>
#include <stdlib.h>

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
