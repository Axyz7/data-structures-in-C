#include <stdio.h>

#define MAX 100 // Optimization: Use macros for magic numbers

int arr[MAX];
int top = -1;

void push(int data) {
    if (top >= MAX - 1) { // Fixed: Buffer overflow check
        printf("Stack Overflow\n");
        return;
    }
    arr[++top] = data; // Optimization: Pre-increment combines two lines into one
}

void pop() {
    if (top == -1) {
        printf("Stack Underflow\n");
        return;
    }
    printf("Element popped: %d\n", arr[top--]); // Post-decrement
}

void peek() {
    if (top == -1) { // Fixed: Added underflow protection
        printf("Stack is empty\n");
        return;
    }
    printf("Peek: %d\n", arr[top]);
}

void display() {
    if (top == -1) {
        printf("Stack is empty\n");
        return;
    }
    for(int i = top; i >= 0; i--) { // Optimization: Display top-down, which is standard for stacks
        printf("%d\n", arr[i]);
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
            case 0: return 0; // Fixed: Standard exit code is 0, not 1
            default: printf("Invalid choice\n");
        }
    }
    return 0;
}