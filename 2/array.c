#include <stdio.h>

#define MAX_SIZE 100

int main() {
    int arr[MAX_SIZE];
    int size = 0;
    int choice, i, pos, val;

    for(;;) {
        printf("\n--- 1-D Array Operations ---\n");
        printf("1. Creation (Input Array)\n");
        printf("2. Insertion\n");
        printf("3. Traversal (Display)\n");
        printf("4. Deletion\n");
        printf("5. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1: // Creation
                printf("Enter number of elements: ");
                scanf("%d", &size);
                printf("Enter %d elements: ", size);
                for(i = 0; i < size; i++) {
                    scanf("%d", &arr[i]);
                }
                break;

            case 2: // Insertion
                printf("Enter position (0 to %d) and value: ", size);
                scanf("%d %d", &pos, &val); 
                // Shift elements to the right
                for(i = size ; i > pos; i--) {
                    arr[i ] = arr[i-1];
                }
                arr[pos] = val; 
                size++;
                break;

            case 3: // Traversall;op0p'm,,.
                printf("Array elements: ");
                for(i = 0; i < size; i++) {
                    printf("%d ", arr[i]);
                }
                printf("\n");
                break;

            case 4: // Deletion
                printf("Enter position to delete (0 to %d): ", size - 1);
                scanf("%d", &pos);
                // Shift elements to the left
                for(i = pos; i < size - 1; i++) {
                    arr[i] = arr[i+1];
                }
                size--;
                break;

            case 5:
                return 0;

            default:
                printf("Invalid choice.\n");
        }
    }
}