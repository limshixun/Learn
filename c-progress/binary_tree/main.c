#include "binary_tree.h"

int main() {
  TreeNode *root = create_node("something");
  insert_value(root, "another");
  print_tree(root);
  return 0;
}
