#include <stdio.h>
#include <stdlib.h> 

#define MAX 10

int adjMatrix[MAX][MAX];
int n;

void init(){
    for(int i=0; i<MAX; i++){
        for(int j=0; j<MAX; j++){
            adjMatrix[i][j] = 0;
        }
    }
}

void addEdge(int i, int j){
    adjMatrix[i][j] = 1;
    adjMatrix[j][i] = 1;
}

void removeEdge(int i, int j){
    adjMatrix[i][j] = 0;
    adjMatrix[j][i] = 0;
}

void addVertex(){
    n++;
}

void removeVertex(int v){
    if(v>=n) return;
    for(int i=v; i<n-1; i++){
        for(int j=0; j<n; j++){
            adjMatrix[i][j] = adjMatrix[i+1][j];
    for(int i=0; i<n-1; i++){
        for(int j=v; j<n-1; j++){
            adjMatrix[i][j] = adjMatrix[i][j+1];
        }
    }
    n--;
}

void display(){
    for(int i=0; i<n; i++){
        for(int j=0; j<n; j++){
            printf("%d ", adjMatrix[i][j]);
        }
        printf("\n");
    }
}

int main(){
    init();
    while(1){
        printf("1. Add Edge\n2. Remove Edge\n3. Add Vertex\n4. Remove Vertex\n5. Display Graph\n6. Exit\n");
        int choice, i, j;
        scanf("%d", &choice);
        switch(choice){
            case 1:
                printf("Enter vertices to add edge (i j): ");
                scanf("%d %d", &i, &j);
                addEdge(i, j);
                break;
            case 2:
                printf("Enter vertices to remove edge (i j): ");
                scanf("%d %d", &i, &j);
                removeEdge(i, j);
                break;
            case 3:
                addVertex();
                break;
            case 4:
                printf("Enter vertex to remove: ");
                scanf("%d", &i);
                removeVertex(i);
                break;
            case 5:
                display();
                break;
            case 6:
                exit(0);
            default:
                printf("Invalid choice!\n");
        }
    }
}