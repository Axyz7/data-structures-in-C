#include <stdio.h>
#include <stdlib.h>

void mergeSortRec(int arr[], int temp[], int left, int right)
{
    if (left >= right)
        return;

    int mid = left + (right - left) / 2;

    mergeSortRec(arr, temp, left, mid);
    mergeSortRec(arr, temp, mid + 1, right);

    // Merge directly into the temp array
    int i = left, j = mid + 1, k = left;
    while (i <= mid && j <= right)
        temp[k++] = (arr[i] <= arr[j]) ? arr[i++] : arr[j++];

    // Sweep up any remaining elements
    while (i <= mid)
        temp[k++] = arr[i++];
    while (j <= right)
        temp[k++] = arr[j++];

    // Copy the sorted segment back to the original array=
    for (i = left; i <= right; i++)
        arr[i] = temp[i];
}

// Allocates memory exactly ONCE
void mergeSort(int arr[], int size)
{
    int *temp = (int *)malloc(size * sizeof(int));
    if (!temp)
        return;

    mergeSortRec(arr, temp, 0, size - 1);

    free(temp);
}

int main()
{
    int arr[] = {12, 11, 13, 5, 6, 7};
    int size = sizeof(arr) / sizeof(arr[0]);

    mergeSort(arr, size);

    for (int i = 0; i < size; i++)
    {
        printf("%d ", arr[i]);
    }
    printf("\n");

    return 0;
}