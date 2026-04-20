#include <stdio.h>
#include <stdlib.h>

// 1. Define the Node
typedef struct node {
    int data;
    struct node* next;
} node;

// 2. Encapsulate the List State (No Global Variables!)
typedef struct {
    node* tail;
    int length;
} CircularList;

// Initialize a new empty list
CircularList* createList() {
    CircularList* list = (CircularList*)malloc(sizeof(CircularList));
    if (!list) exit(1);
    list->tail = NULL;
    list->length = 0;
    return list;
}

// Helper to create a node
node* createNode(int data) {
    node* newNode = (node*)malloc(sizeof(node));
    if (!newNode) {
        printf("Memory allocation failed.\n");
        exit(1);
    }
    newNode->data = data;
    newNode->next = NULL;
    return newNode;
}

// --- INSERTION OPERATIONS ---

void insertAtBeginning(CircularList* list, int data) {
    node* newNode = createNode(data);
    if (list->tail == NULL) {
        newNode->next = newNode;
        list->tail = newNode;
    } else {
        newNode->next = list->tail->next; // Point new node to current head
        list->tail->next = newNode;       // Tail now points to new head
    }
    list->length++;
}

void insertAtEnd(CircularList* list, int data) {
    node* newNode = createNode(data);
    if (list->tail == NULL) {
        newNode->next = newNode;
        list->tail = newNode;
    } else {
        newNode->next = list->tail->next; 
        list->tail->next = newNode;
        list->tail = newNode; // Only difference from insertAtBeginning!
    }
    list->length++;
}

void insertAtPosition(CircularList* list, int position, int data) {
    if (position <= 1) { 
        insertAtBeginning(list, data); 
        return; 
    }
    if (position > list->length) { 
        insertAtEnd(list, data); 
        return; 
    }
    
    node* temp = list->tail->next; // Start at the head
    for (int i = 1; i < position - 1; i++) {
        temp = temp->next;
    }
    
    node* newNode = createNode(data);
    newNode->next = temp->next;
    temp->next = newNode;
    list->length++;
}

// --- DELETION OPERATIONS ---

void deleteFromBeginning(CircularList* list) {
    if (list->tail == NULL) {
        printf("List is empty.\n");
        return;
    }
    
    node* head = list->tail->next;
    if (head == list->tail) { // Only one node in the list
        free(head);
        list->tail = NULL;
    } else {
        list->tail->next = head->next; // Tail bypasses the old head
        free(head);
    }
    list->length--;
}

void deleteFromEnd(CircularList* list) {
    if (list->tail == NULL) {
        printf("List is empty.\n");
        return;
    }
    
    node* head = list->tail->next;
    if (head == list->tail) { 
        deleteFromBeginning(list);
        return; 
    }
    
    node* temp = head;
    // Traverse to the 2nd-to-last node
    while (temp->next != list->tail) {
        temp = temp->next;
    }
    
    temp->next = head; // 2nd-to-last node now points to head
    free(list->tail);  // Free the actual last node
    list->tail = temp; // Update tail pointer
    list->length--;
}

void deleteFromPosition(CircularList* list, int position) {
    if (list->tail == NULL || position < 1 || position > list->length) {
        printf("Invalid position or empty list.\n");
        return;
    }
    if (position == 1) { 
        deleteFromBeginning(list); 
        return; 
    }
    if (position == list->length) { 
        deleteFromEnd(list); 
        return; 
    }
    
    node* temp = list->tail->next; // Start at head
    for (int i = 1; i < position - 1; i++) {
        temp = temp->next;
    }
    
    node* nodeToDelete = temp->next;
    temp->next = nodeToDelete->next; // Bypass the node
    free(nodeToDelete);
    list->length--;
}

// --- UTILITY OPERATIONS ---

void displayList(CircularList* list) {
    if (list->tail == NULL) {
        printf("List is empty.\n");
        return;
    }
    
    node* temp = list->tail->next; // Start at head
    printf("List: ");
    do {
        printf("%d -> ", temp->data);
        temp = temp->next;
    } while (temp != list->tail->next); // Stop when we loop back to head
    printf("(head)\n");
}

void search(CircularList* list, int data) {
    if (list->tail == NULL) {
        printf("List is empty.\n");
        return;
    }
    
    node* temp = list->tail->next;
    int pos = 1;
    do {
        if (temp->data == data) {
            printf("Found %d at position %d.\n", data, pos);
            return;
        }
        temp = temp->next;
        pos++;
    } while (temp != list->tail->next);
    
    printf("%d not found in the list.\n", data);
}

int main() {
    // 3. Initialize the encapsulated list
    CircularList* myList = createList();
    int choice, data, position;

    do {
        printf("\n--- Optimized CLL Operations ---\n");
        printf("1. Insert Beginning  2. Insert End  3. Insert Position\n");
        printf("4. Delete Beginning  5. Delete End  6. Delete Position\n");
        printf("7. Display List      8. Display Size 9. Search\n0. Exit\n");
        printf("Choice: ");
        if (scanf("%d", &choice) != 1) break;

        switch (choice) {
            case 1:
                printf("Data: "); scanf("%d", &data);
                insertAtBeginning(myList, data);
                break;
            case 2:
                printf("Data: "); scanf("%d", &data);
                insertAtEnd(myList, data);
                break;
            case 3:
                printf("Data: "); scanf("%d", &data);
                printf("Position: "); scanf("%d", &position);
                insertAtPosition(myList, position, data);
                break;
            case 4:
                deleteFromBeginning(myList);
                break;
            case 5:
                deleteFromEnd(myList);
                break;
            case 6:
                printf("Position: "); scanf("%d", &position);
                deleteFromPosition(myList, position);
                break;
            case 7:
                displayList(myList);
                break;
            case 8:
                printf("Length = %d\n", myList->length);
                break;
            case 9:
                printf("Search for: "); scanf("%d", &data);
                search(myList, data);
                break;
            case 0:
                printf("Exiting...\n");
                break;
            default:
                printf("Invalid choice.\n");
        }
    } while (choice != 0);
    
    return 0;
}