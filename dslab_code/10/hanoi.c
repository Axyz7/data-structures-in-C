#include <stdio.h>

int movecount = 1;

void towerOfHanoi(int n, char start, char aux, char dest)
{
    if (n == 1)
    {
        printf("%d: move disk 1 from %c to %c\n", movecount++, start, dest);
        return;
    }
    towerOfHanoi(n - 1, start, dest, aux);
    printf("%d: move disk %d from %c to %c\n", movecount++, n, start, dest);
    towerOfHanoi(n - 1, aux, start, dest);
}

int main()
{
    int n;
    while (printf("Enter the number of disks: ") && scanf("%d", &n))
    {
        movecount=1;
        printf("\nSequence of moves in the TowerofHanoi:\n");
        // A = Source, C = Destination, B= Auxiliary
        towerOfHanoi(n, 'A', 'B', 'C');
        printf("\n");
    }
    return 0;
}