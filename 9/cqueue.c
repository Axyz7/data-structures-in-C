#include <stdio.h>
#include <stdlib.h>

#define MAX_SIZE 5

// Renamed from 'Node' to 'Queue' for structural accuracy
struct Queue {
    int items[MAX_SIZE];
    int front;
    int rear;
    int size;
};

// Single pointers are sufficient for modifying struct members
void insert(struct Queue* q, int data);
void delete(struct Queue* q);
void display(struct Queue* q);

int main() {
    // Allocate memory for the Queue
    struct Queue* q = (struct Queue*)malloc(sizeof(struct Queue));
    if (q == NULL) {
        printf("Memory allocation failed.\n");
        return 1;
    }
    
    q->size = 0;
    q->front = 0;
    q->rear = -1;

    int choice, data;

    do {
        printf("\n--- Queue Operations ---\n");
        printf("1. Insert\n");
        printf("2. Delete\n");
        printf("3. Display\n");
        printf("0. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                printf("Enter data to insert: ");
                scanf("%d", &data);
                insert(q, data);
                break;
            case 2:
                delete(q);
                break;
            case 3:
                display(q);
                break;
            case 0:
                printf("Exiting program.\n");
                break;
            default:
                printf("Invalid choice! Please try again.\n");
        }
    } while (choice != 0);

    free(q); // Prevent memory leaks
    return 0;
}

void insert(struct Queue* q, int data) {
    if (q->size == MAX_SIZE) {
        printf("Queue is full (Overflow).\n");
        return;
    }
    // Calculate new rear and assign data
    q->rear = (q->rear + 1) % MAX_SIZE;
    q->items[q->rear] = data; 
    q->size++; // Increment state
    
    printf("Inserted %d\n", data);
}

void delete(struct Queue* q) {
    if (q->size == 0) {
        printf("Queue is empty (Underflow).\n");
        return;
    }
    // Capture data before moving the front pointer
    int deletedData = q->items[q->front];
    q->front = (q->front + 1) % MAX_SIZE;
    q->size--; // Decrement state
    
    printf("Deleted %d\n", deletedData);
}

void display(struct Queue* q) {
    if (q->size == 0) {
        printf("Queue is empty.\n");
        return;
    }
    
    printf("Queue: ");
    int current = q->front;
    
    // Iterate exactly 'size' times, wrapping around if necessary
    for (int i = 0; i < q->size; i++) {
        printf("%d ", q->items[current]);
        current = (current + 1) % MAX_SIZE;
    }
    printf("\n");
}