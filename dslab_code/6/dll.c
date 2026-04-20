#include <stdio.h>
#include <stdlib.h>

// 1. Define the DLL Node
typedef struct node {
    int data;
    struct node* prev;
    struct node* next;
} node;

// 2. Encapsulate the List State
typedef struct {
    node* head;
    node* tail;
    int length;
} DoublyLinkedList;

// Initialize an empty list
DoublyLinkedList* createList() {
    DoublyLinkedList* list = (DoublyLinkedList*)malloc(sizeof(DoublyLinkedList));
    if (!list) exit(1);
    list->head = NULL;
    list->tail = NULL;
    list->length = 0;
    return list;
}

// Helper to create a new node
node* createNode(int data) {
    node* newNode = (node*)malloc(sizeof(node));
    if (!newNode) exit(1);
    newNode->data = data;
    newNode->prev = NULL;
    newNode->next = NULL;
    return newNode;
}

// Helper: Smart Traversal O(N/2)
node* getNodeAt(DoublyLinkedList* list, int position) {
    node* temp;
    if (position <= list->length / 2) {
        // Traverse forward from head
        temp = list->head;
        for (int i = 1; i < position; i++) temp = temp->next;
    } else {
        // Traverse backward from tail
        temp = list->tail;
        for (int i = list->length; i > position; i--) temp = temp->prev;
    }
    return temp;
}

// --- INSERTION OPERATIONS ---

void insertAtBeginning(DoublyLinkedList* list, int data) {
    node* newNode = createNode(data);
    if (list->length == 0) {
        list->head = list->tail = newNode;
    } else {
        newNode->next = list->head;
        list->head->prev = newNode;
        list->head = newNode;
    }
    list->length++;
}

void insertAtEnd(DoublyLinkedList* list, int data) {
    node* newNode = createNode(data);
    if (list->length == 0) {
        list->head = list->tail = newNode;
    } else {
        newNode->prev = list->tail;
        list->tail->next = newNode;
        list->tail = newNode;
    }
    list->length++;
}

void insertAtPosition(DoublyLinkedList* list, int position, int data) {
    if (position < 1 || position > list->length + 1) {
        printf("Invalid position.\n");
        return;
    }
    if (position == 1) { insertAtBeginning(list, data); return; }
    if (position == list->length + 1) { insertAtEnd(list, data); return; }

    node* temp = getNodeAt(list, position);
    node* newNode = createNode(data);

    // The 4-pointer update for middle insertion
    newNode->prev = temp->prev;
    newNode->next = temp;
    temp->prev->next = newNode;
    temp->prev = newNode;
    
    list->length++;
}

// --- DELETION OPERATIONS ---

void deleteFromBeginning(DoublyLinkedList* list) {
    if (list->length == 0) {
        printf("List is empty.\n");
        return;
    }
    node* nodeToDelete = list->head;
    if (list->length == 1) {
        list->head = list->tail = NULL;
    } else {
        list->head = list->head->next;
        list->head->prev = NULL;
    }
    free(nodeToDelete);
    list->length--;
}

void deleteFromEnd(DoublyLinkedList* list) {
    if (list->length == 0) {
        printf("List is empty.\n");
        return;
    }
    node* nodeToDelete = list->tail;
    if (list->length == 1) {
        list->head = list->tail = NULL;
    } else {
        list->tail = list->tail->prev;
        list->tail->next = NULL;
    }
    free(nodeToDelete);
    list->length--;
}

void deleteFromPosition(DoublyLinkedList* list, int position) {
    if (position < 1 || position > list->length) {
        printf("Invalid position.\n");
        return;
    }
    if (position == 1) { deleteFromBeginning(list); return; }
    if (position == list->length) { deleteFromEnd(list); return; }

    // O(1) deletion after O(N/2) traversal
    node* nodeToDelete = getNodeAt(list, position);
    nodeToDelete->prev->next = nodeToDelete->next;
    nodeToDelete->next->prev = nodeToDelete->prev;
    
    free(nodeToDelete);
    list->length--;
}

// --- DISPLAY & REVERSE OPERATIONS ---

void displayForward(DoublyLinkedList* list) {
    if (list->length == 0) { printf("List is empty.\n"); return; }
    node* temp = list->head;
    printf("Forward: NULL <- ");
    while (temp != NULL) {
        printf("%d <-> ", temp->data);
        temp = temp->next;
    }
    printf("NULL\n");
}

void displayBackward(DoublyLinkedList* list) {
    if (list->length == 0) { printf("List is empty.\n"); return; }
    node* temp = list->tail;
    printf("Backward: NULL <- ");
    while (temp != NULL) {
        printf("%d <-> ", temp->data);
        temp = temp->prev;
    }
    printf("NULL\n");
}

void reverseList(DoublyLinkedList* list) {
    if (list->length <= 1) return; // Nothing to reverse

    node* current = list->head;
    node* temp = NULL;

    // Swap next and prev for all nodes
    while (current != NULL) {
        temp = current->prev;
        current->prev = current->next;
        current->next = temp;
        current = current->prev; // Move to the next node (which is now in prev)
    }

    // Swap head and tail pointers
    temp = list->head;
    list->head = list->tail;
    list->tail = temp;
    printf("List reversed successfully.\n");
}

// --- MENU DRIVEN MAIN ---

int main() {
    DoublyLinkedList* list = createList();
    int choice, data, position;

    do {
        printf("\n--- Doubly Linked List Operations ---\n");
        printf("1. Insert Beginning  2. Insert End     3. Insert Position\n");
        printf("4. Delete Beginning  5. Delete End     6. Delete Position\n");
        printf("7. Display Forward   8. Display Back   9. Reverse List\n0. Exit\n");
        printf("Choice: ");
        if (scanf("%d", &choice) != 1) break;

        switch (choice) {
            case 1: printf("Data: "); scanf("%d", &data); insertAtBeginning(list, data); displayForward(list); break;
            case 2: printf("Data: "); scanf("%d", &data); insertAtEnd(list, data); displayForward(list);break;
            case 3: printf("Data: "); scanf("%d", &data); printf("Position: "); scanf("%d", &position); insertAtPosition(list, position, data); displayForward(list);break;
            case 4: deleteFromBeginning(list);displayForward(list); break;
            case 5: deleteFromEnd(list);displayForward(list); break;
            case 6: printf("Position: "); scanf("%d", &position); deleteFromPosition(list, position); displayForward(list);break;
            case 7: displayForward(list); break;
            case 8: displayBackward(list); break;
            case 9: reverseList(list); displayForward(list);break;
            case 0: printf("Exiting...\n"); break;
            default: printf("Invalid choice.\n");
        }
    } while (choice != 0);

    return 0;
}