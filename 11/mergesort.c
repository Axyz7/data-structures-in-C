#include <stdio.h>
#include <stdlib.h>

void merge(int arr[], int left, int mid, int right) {

  int leftSize = mid - left + 1;
  int rightSize = right - mid;

  // Temporary arrays (could also use one temp of size right-left+1)
  int *L = (int *)malloc(leftSize * sizeof(int));
  int *R = (int *)malloc(rightSize * sizeof(int));

  // Copy data to temp arrays
  for (int i = 0; i < leftSize; i++)
    L[i] = arr[left + i];
  for (int j = 0; j < rightSize; j++)
    R[j] = arr[mid + 1 + j];

  int i = 0, j = 0;
  int k = left; // k = position in original array

  // MERGE: always pick the smaller element
  while (i < leftSize && j < rightSize) {
    if (L[i] <= R[j]) { // <= keeps it STABLE (equal elements keep order)
      arr[k++] = L[i++];
    } else {
      arr[k++] = R[j++];
    }
  }

  // Copy remaining elements (only ONE of these loops will execute)
  while (i < leftSize)
    arr[k++] = L[i++];
  while (j < rightSize)
    arr[k++] = R[j++];

  free(L);
  free(R);
}

void mergeSort(int arr[], int left, int right) {
  if (left >= right)
    return; // base case: 1 element = sorted

  int mid = left + (right - left) / 2; 

  mergeSort(arr, left, mid);      // sort left half
  mergeSort(arr, mid + 1, right); // sort right half
  merge(arr, left, mid, right);   // merge sorted halves
}

int main() {
  int arr[] = {12, 11, 13, 5, 6, 7};
  int size = sizeof(arr) / sizeof(arr[0]);

  mergeSort(arr, size);

  for (int i = 0; i < size; i++) {
    printf("%d ", arr[i]);
  }
  printf("\n");

  return 0;
}