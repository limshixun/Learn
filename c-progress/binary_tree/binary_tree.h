#ifndef BINARY_TREE
#define BINARY_TREE

typedef struct TreeNode {
  char *value;
  struct TreeNode *left;
  struct TreeNode *right;
} TreeNode;

TreeNode *create_node(char *str);
TreeNode *insert_value(TreeNode *parent, char *str);
void print_tree(TreeNode *node);

#endif
