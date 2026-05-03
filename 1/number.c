#include <stdio.h>
#include <string.h>

void printBinary(int n) {
    int i;
    // Iterate from 7 down to 0 (for 8 bits)
    for (i = 7; i >= 0; i--) {
        int k = n >> i; // Right shift
        print("%d",k&1);
    }
}

int main() {
    char name[50];
    int i;

    printf("Enter your First Name: ");
    scanf("%s", name);

    printf("\n%-10s %-10s %-10s %-10s %-10s\n", "Char", "Decimal", "Hex", "Octal", "Binary");
    printf("------------------------------------------------------------\n");

    for(i = 0; i < strlen(name); i++) {
        char ch = name[i];
        int val = (int)ch;

        printf("%-10c ", ch);      
        printf("%-10d ", val);     
        printf("%-10X ", val);     
        printf("%-10o ", val);    
        
        printBinary(val);
        printf("\n");
    }
    return 0;
}