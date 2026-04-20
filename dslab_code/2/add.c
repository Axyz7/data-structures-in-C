#include <stdio.h>

int main() {
    int n, i;
    int arr1[50], arr2[50], sumArr[50];

    printf("Enter the size of the arrays: ");
    scanf("%d", &n);

    printf("Enter elements for first array:\n");
    for(i = 0; i < n; i++) {
        scanf("%d", &arr1[i]);
    }

    printf("Enter elements for second array:\n");
    for(i = 0; i < n; i++) {
        scanf("%d", &arr2[i]);
        sumArr[i] = arr1[i] + arr2[i];
    }

    printf("\nResultant Array (Sum):\n");
    for(i = 0; i < n; i++) {
        printf("%d ", sumArr[i]);
    }
    printf("\n");

    return 0;
}