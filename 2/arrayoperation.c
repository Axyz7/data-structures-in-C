#include <stdio.h>
#include <stdlib.h>

typedef struct Array {
    int *A;
    int size;
    int length;
}Array;

void create(Array *arr){
    printf("Enter size of array: ");
    scanf("%d", &arr->size);
    arr->A = (int *)malloc(arr->size * sizeof(int));
    arr->length = 0;
}

void insert(Array *arr){
    int index, value;
    printf("Enter index and value to insert: ");
    scanf("%d %d", &index, &value);
    if(index >= 0 && index <= arr->length && arr->length < arr->size){
        for(int i = arr->length; i > index; i--){
            arr->A[i] = arr->A[i - 1];
        }
    } else {
        printf("Invalid index or array full\n");
    }
    arr->A[index]=value;
    arr->length++;

}

void printarray(Array *arr){
    for(int i = 0; i < arr->length; i++){
        printf("%d ", arr->A[i]);
    }
    printf("\n");
}

void delete(Array *arr){
    int index;
    printf("Enter index to delete: ");
    scanf("%d ", &index);
    if(index >= 0 && index < arr->length){
        for(int i = index; i < arr->length-1; i++){
            arr->A[i] = arr->A[i + 1];
        }
    } else {
        printf("Invalid index\n");
    }
    arr->length--;

}

int main(){
    Array arr;
    
    while (1)
    {
    printf("1. Create Array\n2. Insert Element\n3. Print Array\n4. Delete Element\n5. Exit\n");
    printf("Enter your choice: ");
    int choice;
    scanf("%d", &choice);
    switch(choice){
        case 1:
            create(&arr);
            break;
        case 2:
            insert(&arr);
            break;
        case 3:
            printarray(&arr);
            break;
        case 4:
            delete(&arr);
            break;
        case 5:
            exit(0);
        default:
            printf("Invalid option\n");
    }
   
}
 return 0;
}