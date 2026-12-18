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

void free_tree(TreeNode *root) {
  if (!root) {
    return;
  }
  free_tree(root->left);
  free_tree(root->right);

  free(root->value);
  root->value = NULL;
  free(root);
}

TreeNode *find_node(TreeNode *root, char *value) {
  if (!root || !value || !root->value) {
    perror("cannot find node when tree node / value is null");
    return NULL;
  }
  const int compare = strcmp(value, root->value);
  if (compare < 0) {
    return find_node(root->left, value);
  } else if (compare > 0) {
    return find_node(root->right, value);
  } else {
    return root;
  }
  return NULL;
}

// Smaller auxiliary space than recursion (temporary spaces used during
// execution)
TreeNode *find_node_loop(TreeNode *root, const char *value) {
  if (!root || !value || !root->value) {
    return NULL;
  }

  TreeNode *curr = root;
  while (curr != NULL) {
    const int compare = strcmp(value, curr->value);
    if (compare == 0) {
      return curr;
    } else if (compare < 0) {
      curr = curr->left;
    } else {
      curr = curr->right;
    }
  }
  return NULL;
}

TreeNode *max_node(TreeNode *root) {
  if (!root || !root->value) {
    return NULL;
  }
  if (root->right) {
    return max_node(root->right);
  }
  return root;
}

TreeNode *min_node(TreeNode *root) {
  if (!root || !root->value) {
    return NULL;
  }
  if (!root->left) {
    return min_node(root->left);
  }
  return root;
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
  if (strcmp(str, node->value) <= 0) {
    node->left = insert_value(node->left, str);
  } else {
    node->right = insert_value(node->right, str);
  }
  return node;
}

TreeNode *delete_node(TreeNode *root, char *value) {
  if (!root || !value || !root->value) {
    return NULL;
  }

  const int compare = strcmp(value, root->value);
  if (compare < 0) {
    root->left = delete_node(root->left, value);
  } else if (compare > 0) {
    root->right = delete_node(root->right, value);
  } else {
    if ((root->left && !root->right) || (!root->left && root->right)) {
      TreeNode *successor = root->left ? root->left : root->right;
      free(root->value);
      free(root);
      root = NULL;
      return successor;
    } else if (!root->left && !root->right) {
      free(root->value);
      free(root);
      root = NULL;
      return NULL;
    } else {
      // Find the smallest node to the target and make it the successor
      TreeNode *successor = min_node(root->right);
      // Copy the successor value so that the node could be free
      char *copy = strdup(successor->value);
      // Since strdup allocate memory, check if success
      if (!copy) {
        perror("Failed to allocate memory");
        return root;
      }
      // Free root's string value before reassign pointer
      free(root->value);
      // Assign the target's value to the successor's value
      root->value = copy;
      // Delete successor node
      root->right = delete_node(root->right, successor->value);
      return root;
    }
  }
  return root;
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

size_t max_depth(TreeNode *node) {
  if (!node) {
    return 0;
  }
  size_t left = max_depth(node->left);
  size_t right = max_depth(node->right);
  return 1 + (left > right ? left : right);
}

TreeNode **push_node(TreeNode **stack, size_t *cap, size_t *top,
                     TreeNode *new_node) {
  if (!stack || !cap || !top || !new_node) {
    return stack;
  }
  // Expand stack size
  if (*top == *cap) {
    size_t new_cap = *cap * 2;
    TreeNode **temp_stack = realloc(stack, sizeof(*stack) * new_cap);
    if (!temp_stack) {
      perror("Failed to realloc stack to new cap");
      return stack;
    }
    *cap = new_cap;
    stack = temp_stack;
  }
  // Push to stack
  stack[(*top)++] = new_node;
  return stack;
}

void print_tree_queue(TreeNode *node) {
  if (!node) {
    return;
  }
  size_t cap = 16;
  size_t head = 0;
  size_t tail = 0;

  TreeNode **queue = malloc(sizeof(*queue) * cap);
  if (!queue) {
    perror("Failed to malloc queue");
    return;
  }

  // Put node in index 0 and increment tail
  queue[tail++] = node;
  while (head < tail) {
    TreeNode *curr = queue[head++];
    printf("(%s)", curr->value);
    if (curr->left) {
      queue = push_node(queue, &cap, &tail, curr->left);
    }
    if (curr->right) {
      queue = push_node(queue, &cap, &tail, curr->right);
    }
  }
  printf("\n");
  free(queue);
  queue = NULL;
}

void print_tree_stack(TreeNode *node) {
  if (!node) {
    return;
  }
  size_t cap = 16;
  size_t top = 1; // Track top of stack

  TreeNode **stack = malloc(cap * sizeof(*stack));
  if (!stack) {
    perror("Failed to allocate stack");
    return;
  }
  stack[0] = node;
  while (top > 0) {
    // Pop the top stack
    const TreeNode *curr = stack[--top];
    printf("(%s)", curr->value);
    // Push right first to evaluate after left
    if (curr->right) {
      stack = push_node(stack, &cap, &top, curr->right);
    }
    // Push left later to evaluate next
    if (curr->left) {
      stack = push_node(stack, &cap, &top, curr->left);
    }
  }
  free(stack);
  stack = NULL;
}

void print_tree_indented(const TreeNode *node, int max_depth) {
  if (!node) {
    return;
  }
  int indent = 4;

  print_tree_indented(node->right, max_depth + indent);
  for (int i = 0; i < max_depth; i++) {
    printf("  ");
  }
  printf("%s\n", node->value ? node->value : "(null)");
  print_tree_indented(node->left, max_depth + indent);
}

TreeNode *breadth_first_search(TreeNode *root, char *value) {
  if (!root || !root->value || !value) {
    return NULL;
  }
  size_t cap = 8;
  size_t tail = 0;
  // need head pointer because we will not be removing item from array,
  // instead just move head pointer.
  size_t head = 0;
  TreeNode **queue = malloc(sizeof(TreeNode *) * cap);
  if (!queue) {
    perror("Failed to allocate memory for queue");
    return NULL;
  }
  queue[tail++] = root;
  while (head < tail) {
    TreeNode *node = queue[head++];
    const int compare = strcmp(value, node->value);
    if (compare == 0) {
      free(queue);
      return node;
    }
    if (node->left) {
      queue = push_node(queue, &cap, &tail, node->left);
    }
    if (node->right) {
      queue = push_node(queue, &cap, &tail, node->right);
    }
  }
  free(queue);
  return NULL;
}
