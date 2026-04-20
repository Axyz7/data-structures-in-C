#include <stdio.h>

void main(){
    int rows, cols;
    printf("Enter number of rows and columns: ");
    scanf("%d %d", &rows, &cols);
    
    int arr[rows][cols],transpose[cols][rows];

    printf("Enter elements of the 2D array (%d x %d):\n", rows, cols);
    for(int i = 0; i < rows; i++){
        for(int j = 0; j < cols; j++){
            scanf("%d", &arr[i][j]);
        }
    }
    printf("Transpose of the matrix is:\n");
    for (int j = 0; j < cols; j++)
    {
        for (int i = 0; i < rows; i++)
        {
            transpose[j][i] = arr[i][j];
            printf("%d ", transpose[j][i]);
        }
        printf("\n");
    } 
    printf("\nMultiplication of the matrix with its transpose is:\n ");
    for (int i = 0; i < rows; i++)
    {
        for (size_t j = 0; j < rows; j++)
        {
            int sum = 0; 
            for (int k = 0; k < cols; k++)
            {
                sum += arr[i][k] * transpose[k][j];
            }
            printf("%d ", sum);
        }
        printf("\n");
    }
}