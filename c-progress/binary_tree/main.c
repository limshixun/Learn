#include "binary_tree.h"
#include <stdio.h>

int main() {
  TreeNode *root = create_node("length");
  insert_value(root, "another");
  insert_value(root, "xantham");
  insert_value(root, "other");
  insert_value(root, "right");
  insert_value(root, "copy");
  insert_value(root, "malaise");
  print_tree_indented(root, 0);
  free_tree(root);
  return 0;
}
