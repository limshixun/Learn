#include <stddef.h>
#ifndef BINARY_TREE
#define BINARY_TREE

typedef struct TreeNode {
  char *value;
  struct TreeNode *left;
  struct TreeNode *right;
} TreeNode;

TreeNode *create_node(char *str);
void free_tree(TreeNode *root);
TreeNode *insert_value(TreeNode *parent, char *str);
void print_tree(TreeNode *node);
void print_tree_stack(TreeNode *node);
void print_tree_queue(TreeNode *node);
void print_tree_indented(const TreeNode *node, int depth);
size_t max_depth(TreeNode *node);
TreeNode *min_node(TreeNode *root);
TreeNode *max_node(TreeNode *root);
TreeNode *breadth_first_search(TreeNode *root, char *value);
TreeNode *find_node(TreeNode *root, char *value);
TreeNode *find_node_loop(TreeNode *root, const char *value);

#endif
