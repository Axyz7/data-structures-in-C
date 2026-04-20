#include <stdio.h>
#define INT_MAX 2147483647
#define INT_MIN -2147483648

void main(){
    printf("enter the number of rows and columns:\n");
    int ROWS,COLS;
    scanf("%d %d",&ROWS,&COLS);
    int arr[ROWS][COLS],maxe=INT_MIN,mine=INT_MAX;
    printf("Enter elements of the 2D array (%d x %d):\n", ROWS, COLS);
    for(int i=0;i<ROWS;i++){
        for(int j=0;j<COLS;j++){
            scanf("%d", &arr[i][j]);
            maxe = (arr[i][j] > maxe) ? arr[i][j] : maxe;
            mine = (arr[i][j] < mine) ? arr[i][j] : mine;
        }
    }
    printf("Maximum element in the 2D array: %d\n", maxe);
    printf("Minimum element in the 2D array: %d\n", mine);
}