#include <stdio.h>

void main(){
    printf("enter the number of rows and columns:\n");
    int ROWS,COLS;
    scanf("%d %d",&ROWS,&COLS);
    int arr[ROWS][COLS];
    printf("Enter elements of the 2D array (%d x %d):\n", ROWS, COLS);
    for(int i=0;i<ROWS;i++){
        for(int j=0;j<COLS;j++){
            scanf("%d", &arr[i][j]);
        }
    }
    printf("Row-wise traversal:\n");
    for(int i=0;i<ROWS;i++){
        for(int j=0;j<COLS;j++){
            printf("%d ", arr[i][j]);       
        }
        printf("\n");
    }
    printf("Column-wise traversal:\n");
    for(int j=0;j<COLS;j++){ 
        for(int i=0;i<ROWS;i++){
            printf("%d ", arr[i][j]);       
        }
        printf("\n");
    }
}