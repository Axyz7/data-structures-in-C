#include <stdio.h>
#include <stdlib.h>

typedef struct node {
    int data;
    struct node* next;
} node;

node* top = NULL;

void push(int data) {
    node* newnode = (node*)malloc(sizeof(node));
    if (!newnode) {
        printf("Heap Overflow (Allocation failed)\n");
        return; // Better to return than exit abruptly
    }
    newnode->data = data;
    newnode->next = top;
    top = newnode;
}

void pop() {
    if (top == NULL) {
        printf("Stack Underflow\n");
        return;
    }
    node* temp = top; // Store the current top
    printf("Element popped: %d\n", top->data);
    top = top->next;  // Move top down
    free(temp);       // CRITICAL FIX: Free the memory to prevent leaks!
}

void peek() {
    if (top == NULL) {
        printf("Stack is empty\n");
        return;
    }
    printf("Peek: %d\n", top->data);
}

void display() {
    if (top == NULL) {
        printf("Stack is empty\n");
        return;
    }
    node* temp = top;
    while (temp != NULL) {
        printf("%d\n", temp->data);
        temp = temp->next;
    }
}

int main() {
    int choice, data;
    while(1) {
        printf("\n1=push, 2=pop, 3=peek, 4=display, 0=exit\n: ");
        scanf("%d", &choice);
        switch (choice) {
            case 1: 
                printf("Element to push: ");
                scanf("%d", &data);
                push(data);
                break;
            case 2: pop(); break;
            case 3: peek(); break;
            case 4: display(); break;
            case 0: return 0;
            default: printf("Invalid choice\n");
        }
    }
    return 0;
}