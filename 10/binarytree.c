#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>

#define max 10

typedef struct node {
  int data;
  struct node *left;
  struct node *right;
} node;

typedef struct {
  node *arr[max];
  int top;
} stack;

typedef struct {
  node *arr[max];
  int front, rear;
} queue;

// stack

bool stackEmpty(stack *stack) { return stack->top == -1; }
void stackInit(stack *stack) { stack->top = -1; }
void stackPush(stack *stack, node *node) {
  if (stack->top == max - 1) {
    exit(-1);
  }
  stack->arr[++(stack->top)] = node;
}
node *stackPop(stack *stack) {
  if (stack->top == -1) {
    return NULL;
  }
  return stack->arr[stack->top--];
}
node *stackPeek(stack *stack) { return stack->arr[stack->top]; }

// queue

void queueInit(queue *queue) {
  queue->front = 0;
  queue->rear = -1;
}
bool queueEmpty(queue *queue) { return queue->rear == -1; }
void queueEnque(queue *queue, node *node) {
  if (queue->rear == max) {
    exit(-1);
  }
  queue->arr[++queue->rear] = node;
}
node *queueDeque(queue *queue) { return queue->arr[queue->front++]; }
int queueSize(queue *queue) { return queue->rear - queue->front + 1; }

// tree

node *createNode(int data) {
  node *newNode = (node *)malloc(sizeof(node));
  if (!newNode)
    exit(1);
  newNode->data = data;
  newNode->left = NULL;
  newNode->right = NULL;
  return newNode;
}

// inorder

void inorderTraversal(node *root) {
  if (root) {
    inorderTraversal(root->left);
    printf("%d ", root->data);
    inorderTraversal(root->right);
  }
}

void inorderIterative(node *root) {
  if (!root) {
    return;
  }
  stack s;
  stackInit(&s);
  node *cur = root;
  stackPush(&s, root);
  while (cur && !stackEmpty(&s)) {
    while (cur) {
      stackPush(&s, cur);
      cur = cur->left;
    }
    cur = stackPop(&s);
    printf("%d ", cur->data);
    cur = cur->right;
  }
}

// preorder

void preorderTraversal(node *root) {
  if (root) {
    printf("%d ", root->data);
    preorderTraversal(root->left);
    preorderTraversal(root->right);
  }
}

void preorderInterative(node *root) {
  if (!root) {
    return;
  }
  stack s;
  stackInit(&s);
  stackPush(&s, root);
  while (!stackEmpty(&s)) {
    node *temp = stackPop(&s);
    printf("%d ", temp->data);
    if (temp->right) {
      stackPush(&s, temp->right);
    }
    if (temp->left) {
      stackPush(&s, temp->left);
    }
  }
}

void preorderIterative_v2(node *root) {
  stack s;
  stackInit(&s);
  node *curr = root;

  while (curr != NULL || !stackEmpty(&s)) {
    // Drill LEFT, but PROCESS BEFORE pushing
    while (curr != NULL) {
      printf("%d ", curr->data); // ← PROCESS before going left
      stackPush(&s, curr);       //   (in inorder, we process AFTER popping)
      curr = curr->left;
    }

    // Pop and go RIGHT
    curr = stackPop(&s);
    curr = curr->right;
  }
}

// postorder

void postorderTraversal(node *root) {
  if (root) {
    postorderTraversal(root->left);
    postorderTraversal(root->right);
    printf("%d ", root->data);
  }
}

void postorderIterative(node *root) {
  if (!root) {
    return;
  }
  stack s1, s2;
  stackInit(&s1);
  stackInit(&s2);
  stackPush(&s1, root);
  while (!stackEmpty(&s1)) {
    node *n = stackPop(&s1);
    stackPush(&s2, n);
    if (n->left) {
      stackPush(&s2, n->left);
    }
    if (n->right) {
      stackPush(&s2, n->right);
    }
  }
  while (!stackEmpty(&s2)) {
    printf("%d ", stackPop(&s2)->data);
  }
}

void postorderOneStack(node *root) {
  if (root == NULL)
    return;

  stack s;
  stackInit(&s);
  node *curr = root;
  node *lastProcessed = NULL;

  while (curr || !stackEmpty(&s)) {

    // 1. Drill LEFT
    while (curr != NULL) {
      stackPush(&s, curr);
      curr = curr->left;
    }

    // 2. Peek at the top
    node *top = stackPeek(&s);

    // 3. Decision point:
    //    If right child exists AND hasn't been processed yet
    //    → go right (don't pop yet!)
    if (top->right != NULL && top->right != lastProcessed) {
      curr = top->right; // explore right subtree
    }
    // Otherwise: both children done (or don't exist)
    //    → process this node
    else {
      printf("%d ", top->data);
      lastProcessed = stackPop(&s); // mark as processed
      // curr stays NULL, so we'll peek at next stack top
    }
  }
}

// level order

void levelorder(node *root) {
  if (!root) {
    return;
  }
  queue q;
  queueInit(&q);
  queueEnque(&q, root);
  while (!queueEmpty(&q)) {
    node *temp = queueDeque(&q);
    printf("%d ", temp->data);

    if (temp->left) {
      queueEnque(&q, temp->left);
    }
    if (temp->right) {
      queueEnque(&q, temp->right);
    }
  }
}

int main() {
  // manually creating the tree as focus is on traversal
  //       1
  //      / \
  //     2   3
  //    / \
  //   4   5

  node *root = createNode(1);
  root->left = createNode(2);
  root->right = createNode(3);
  root->left->left = createNode(4);
  root->left->right = createNode(5);

  printf("Inorder Traversal: ");
  inorderTraversal(root);
  printf("\n");

  printf("Preorder Traversal: ");
  preorderTraversal(root);
  printf("\n");

  printf("Postorder Traversal: ");
  postorderTraversal(root);
  printf("\n");

  return 0;
}