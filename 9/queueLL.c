#include <stdio.h>
#include <stdlib.h>

struct Node {
    int data;
    struct Node* next;
};

struct Queue {
    struct Node* front;
    struct Node* rear;
};

struct Queue* createQueue();
void insert(struct Queue* q, int data);
void delete(struct Queue* q);
void display(struct Queue* q);

int main() {
    struct Queue* q = createQueue();
    int choice, data;

    do {
        printf("\n\n--- Queue Operations ---\n");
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

    return 0;
}

struct Queue* createQueue() {
    struct Queue* q = (struct Queue*)malloc(sizeof(struct Queue));
    if (!q) exit(1);
    q->front = q->rear = NULL;
    return q;
}

void insert(struct Queue* q, int data) {
    struct Node* newNode = (struct Node*)malloc(sizeof(struct Node));
    if (!newNode) return;
    newNode->data = data;
    newNode->next = NULL;

    // If queue is empty, the new node is both front and rear
    if (q->rear == NULL) {
        q->front = q->rear = newNode;
        printf("Inserted %d\n", data);
        return;
    }

    // Add the new node at the end and update the rear pointer (O(1) complexity)
    q->rear->next = newNode;
    q->rear = newNode;
    printf("Inserted %d\n", data);
}

void delete(struct Queue* q) {
    if (q->front == NULL) {
        printf("Queue is empty (Underflow).\n");
        return;
    }

    // Store the front node to free it, and advance the front pointer
    struct Node* temp = q->front;
    int deletedData = temp->data;
    q->front = q->front->next;

    // If front becomes NULL, the queue is completely empty; update rear to NULL
    if (q->front == NULL) {
        q->rear = NULL;
    }

    printf("Deleted %d\n", deletedData);
    free(temp);
}

void display(struct Queue* q) {
    if (q->front == NULL) {
        printf("Queue is empty.\n");
        return;
    }
    struct Node* temp = q->front;
    printf("Queue: ");
    while (temp != NULL) {
        printf("%d ", temp->data);
        temp = temp->next;
    }
    printf("\n");
}