#include <stdio.h>
#define MAX 100

void swap(int* i, int* j){
    int temp=*i;
    *i=*j;
    *j=temp;
}

int partition(int* array,int low, int high){
    int pivot=array[high];
    int j=low-1;
    for (int i = low; i <=high; i++)
    {
        if (array[i]<pivot)
        {
            j++;
            swap(&array[i],&array[j]);
        }

    }
    swap(&array[j+1], &array[high]);
    return j+1;
}

void quicksort(int* array, int low, int high){
    if(low<high){
        int pivotIndex=partition(array, low, high);

        quicksort(array, low, pivotIndex-1);
        quicksort(array, pivotIndex+1, high);
    }
}

int main(){
    int input[MAX], size;

    printf("enter size:");
    scanf("%d",&size);

    printf("enter elements:\n");
    for (int i = 0; i < size; i++)
    {
        scanf("%d",&input[i]);
    }

    quicksort(input, 0, size-1);
    printf("sorted array:\n");
    for(int i=0;i<size;i++){
        printf("%d ",input[i]);
    }
    printf("\n");
    return 0;
}