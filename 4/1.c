#include <stdio.h>

int main(){
    int arr[] = {18, 4, 5, 3, 12, 9, 4, 1};
    int search[] = {18, 4, 1, 99};
    int arr_size = sizeof(arr) / sizeof(arr[0]);
    int search_size = sizeof(search) / sizeof(search[0]);
    for (int i = 0; i < search_size; i++) {
        int found = 0;
        for (int j = 0; j < arr_size; j++) {
            if (search[i] == arr[j]) {
                found = 1;
                break;
            }
        }
        if (found) {
            printf("%d is found in the array.\n", search[i]);
        } else {
            printf("%d is not found in the array.\n", search[i]);
        }
    }
}