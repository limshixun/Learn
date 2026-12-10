#include "binary_tree.h"

int main() {
  TreeNode *root = create_node("something");
  insert_value(root, "another");
  insert_value(root, "xantham");
  // print_tree(root);
  print_tree_indented(root, 0);
  return 0;
}
