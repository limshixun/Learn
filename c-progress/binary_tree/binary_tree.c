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
  char *value = malloc(sizeof(strlen(str) + 1));
  if (!value) {
    node->value = NULL;
  } else {
    strcpy(node->value, value);
  }
  node->left = NULL;
  node->right = NULL;
  return node;
}

void insert_value(TreeNode *parent, char *str) {
  if (!parent) {
    return;
  }
  if (!parent->value) {
    TreeNode *new_node = create_node(str);
    parent = new_node;
  }
  if (strcmp(parent->value, str) <= 0) {
    insert_value(parent->left, str);
  } else {
    insert_value(parent->right, str);
  }
}

void print_tree(TreeNode *node) {
  if (node->value) {
    printf("%s", node->value);
  }
  if (node->left) {
    print_tree(node->left);
  } else if (node->right) {
    print_tree(node->right);
  }
}
