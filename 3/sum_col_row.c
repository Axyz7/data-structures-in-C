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
    for(int j=0;j<COLS;j++){
        int sum=0;
        for(int i=0;i<ROWS;i++){
            sum+=arr[i][j];
        }
        printf("Column %d sum: %d\n", j+1, sum);
    }
    for(int i=0;i<ROWS;i++){
        int sum=0;
        for(int j=0;j<COLS;j++){
            sum+=arr[i][j];
        }
        printf("Row %d sum: %d\n", i+1, sum);
    }
}