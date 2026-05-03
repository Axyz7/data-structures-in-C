#include <stdio.h>

int main() {
    float arr[10];
    int i;

    printf("Enter 10 floating point numbers:\n");
    for(i = 0; i < 10; i++) {
        scanf("%f", &arr[i]);
    }

    printf("\nValue \t\t Memory Address\n");
    printf("--------------------------------\n");
    for(i = 0; i < 10; i++) {
        printf("%.2f \t\t %p\n", arr[i], (void*)&arr[i]);
    }

    return 0;
}