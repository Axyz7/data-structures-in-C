#include <stdio.h>
#include <stdlib.h>

typedef struct node
{
    int data;
    struct node *left;
    struct node *right;
} node;

node *createNode(int data)
{
    node *newNode = (node *)malloc(sizeof(node));
    if (!newNode)
        exit(1);
    newNode->data = data;
    newNode->left = NULL;
    newNode->right = NULL;
    return newNode;
}

void inorderTraversal(node *root)
{
    if (root)
    {
        inorderTraversal(root->left);
        printf("%d ", root->data);
        inorderTraversal(root->right);
    }
}

void preorderTraversal(node *root)
{
    if (root)
    {
        printf("%d ", root->data);
        preorderTraversal(root->left);
        preorderTraversal(root->right);
    }
}

void postorderTraversal(node *root)
{
    if (root)
    {
        postorderTraversal(root->left);
        postorderTraversal(root->right);
        printf("%d ", root->data);
    }
}

node *search(node *root, int target)
{
    if (root == NULL || root->data == target)
        return root;
    if (root->data < target)
        return search(root->right, target);
    return search(root->left, target);
}

node *insert(node *root, int data)
{
    if (root == NULL)
        return createNode(data);
    if (data < root->data)
        root->left = insert(root->left, data);
    else if (data > root->data)
        root->right = insert(root->right, data);
    return root;
}

node *minVal(node *Node) //find inorder successor
{
    node *current = Node;
    while (current && current->left)
        current = current->left;
    return current;
}

node *delete(node *root, int data)
{
    if (!root)
        return root;
    if (data < root->data)
    {
        root->left = delete(root->left, data);
    }
    else if (data > root->data)
        root->right = delete(root->right, data);
    else
    {
        // 0 or 1 child
        if (root->left == NULL)
        {
            node *temp = root->right;
            free(root);
            return temp;
        }else if (root->right==NULL)
        {
            node*temp=root->left;
            free(root);
            return temp;
        }
        //node with 2 children
        node*temp=minVal(root->right);
        root->data=temp->data;
        root->right=delete(root->right, temp->data);
    }
    return root;
}

int main()
{
    node*root = NULL;
    /*        50
           /     \
          30      70
         /  \    /  \
       20   40  60   80 */

    root = insert(root, 50);
    root = insert(root, 30);
    root = insert(root, 20);
    root = insert(root, 40);
    root = insert(root, 70);
    root = insert(root, 60);
    root = insert(root, 80);

    printf("Inorder Traversal (Sorted): \n");
    inorderTraversal(root);
    printf("\n\n");

    printf("Preorder Traversal: \n");
    preorderTraversal(root);
    printf("\n\n");

    printf("Postorder Traversal: \n");
    postorderTraversal(root);
    printf("\n\n");

    printf("Deleting node 20 (Leaf Node)...\n");
    root = delete(root, 20);
    printf("Inorder after deletion: ");
    inorderTraversal(root);
    printf("\n\n");

    printf("Deleting node 30 (Node with one child)...\n");
    // To demonstrate 1 child, we previously deleted 20. Now 30 only has 40.
    root = delete(root, 30);
    printf("Inorder after deletion: ");
    inorderTraversal(root);
    printf("\n\n");

    printf("Deleting node 50 (Node with two children)...\n");
    root = delete(root, 50);
    printf("Inorder after deletion: ");
    inorderTraversal(root);
    printf("\n");

    return 0;
}