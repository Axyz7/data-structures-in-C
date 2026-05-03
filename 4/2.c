#include <stdio.h>

int smallest_missing_positive(int arr[], int size) {
  int left = 0, right = size - 1;
  while (left <= right) {
    int mid = (left + right) / 2;
    if (arr[mid] > mid + 1)
      right = mid - 1;
    else if (arr[mid] == mid + 1)
      left = mid + 1;
  }
  return left + 1;
}

int main() {
  int arr[] = {1, 2, 3, 5, 6, 7, 8};
  int size = sizeof(arr) / sizeof(arr[0]);
  int result = smallest_missing_positive(arr, size);
  printf("The smallest missing positive integer is: %d\n", result);
}