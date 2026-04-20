#include <stdio.h>

void main(){
    printf("enter the number of rows and columns:\n");
    int ROWS,COLS;
    scanf("%d %d",&ROWS,&COLS);
    int arr[ROWS][COLS],sum=0;
    printf("Enter elements of the 2D array (%d x %d):\n", ROWS, COLS);
    for(int i=0;i<ROWS;i++){
        for(int j=0;j<COLS;j++){
            scanf("%d", &arr[i][j]);
            sum+=arr[i][j];
        }
    }
    printf("Sum of all elements in the 2D array: %d\n", sum);
}