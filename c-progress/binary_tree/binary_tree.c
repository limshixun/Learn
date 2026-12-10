#include "binary_tree.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

TreeNode *create_node(char *str) {
  TreeNode *node = malloc(sizeof(TreeNode));
  if (!node) {
    free(node);
    node = NULL;
    return NULL;
  }
  char *value = malloc(strlen(str) + 1);
  if (!value) {
    free(value);
    value = NULL;
    return NULL;
  }
  strcpy(value, str);
  node->value = value;

  node->left = NULL;
  node->right = NULL;
  return node;
}

TreeNode *insert_value(TreeNode *node, char *str) {
  if (!str) {
    return node;
  }
  if (!node) {
    TreeNode *new_node = create_node(str);
    if (!new_node) {
      printf("Failed to create new node when inserting \"%s \" ", str);
      return NULL;
    }
    return new_node;
  }
  if (strcmp(node->value, str) <= 0) {
    node->left = insert_value(node->left, str);
  } else {
    node->right = insert_value(node->right, str);
  }
  return node;
}

void print_tree(TreeNode *node) {
  if (!node) {
    return;
  }
  if (node->value) {
    printf("%s\n", node->value);
  }
  print_tree(node->left);
  print_tree(node->right);
}

void print_tree_indented(const TreeNode *node, int depth) {
  if (!node) {
    return;
  }
  for (int i = 0; i < depth; i++) {
    printf("  ");
  }
  printf("%s\n", node->value ? node->value : "(null)");
  print_tree_indented(node->left, depth + 1);
  print_tree_indented(node->right, depth + 1);
}
