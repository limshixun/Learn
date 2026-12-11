#include "binary_tree.h"
#include <stdio.h>

int main() {
  TreeNode *root = create_node("something");
  insert_value(root, "another");
  insert_value(root, "xantham");
  print_tree_indented(root, 0);
  print_tree_stack(root);
  print_tree_queue(root);
  return 0;
}
