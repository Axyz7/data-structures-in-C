#include <stdio.h>

int main(){
    printf("Enter the number of subjects: ");
    int size;
    scanf("%d", &size);
    int marks[size];
    for (int i = 0; i < size; i++) {
        printf("Enter marks for subject %d ", i + 1);
        scanf("%d", &marks[i]);
    }   
    int min_max[2] = {marks[0], marks[0]};
    for (int i = 1; i < size; i++) {
        min_max[0] =  marks[i] < min_max[0] ? marks[i] : min_max[0];
        min_max[1] =  marks[i] > min_max[1] ? marks[i] : min_max[1];
    }
    printf("Minimum mark: %d\n", min_max[0]);
    printf("Maximum mark: %d\n", min_max[1]);
}