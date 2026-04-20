#include <stdio.h>
void main() {
    printf("enter the number of rows and columns:\n");
    int rows,cols;
    scanf("%d %d",&rows,&cols);
    int array[rows][cols];
    printf("Enter elements of the 2D array (%d x %d):\n", rows, cols);
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            scanf("%d", &array[i][j]);
        }
    }
    printf("The 2D array is:\n");
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            printf("%d ", array[i][j]);
        }
        printf("\n");
    }
}