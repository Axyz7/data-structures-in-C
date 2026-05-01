#include <stdio.h>
#include <stdlib.h>

struct Node {
  int vertex;
  struct Node *next;
};

struct Graph {
  int numVertices;
  struct Node **adjLists;
  int *visited;
};

struct Node *createNode(int v) {
  struct Node *newNode = (struct Node *)malloc(sizeof(struct Node));
  newNode->vertex = v;
  newNode->next = NULL;
  return newNode;
}

struct Graph *createGraph(int n) {
  struct Graph *newGraph = malloc(sizeof(struct Graph));
  newGraph->numVertices = n;
  newGraph->adjLists = malloc(n * sizeof(struct Node *));
  newGraph->visited = malloc(n * sizeof(int));
  for (int i = 0; i < n; i++) {
    newGraph->adjLists[i] = NULL;
    newGraph->visited[i] = 0;
  }
  return newGraph;
}

void addEdge(struct Graph *graph, int src, int dest) {
  struct Node *newNode = createNode(dest);
  newNode->next = graph->adjLists[src];
  graph->adjLists[src] = newNode;

  newNode = createNode(src);
  newNode->next = graph->adjLists[dest];
  graph->adjLists[dest] = newNode;
}

void removeEdge(struct Graph *graph, int src, int dest) {
  struct Node *temp = graph->adjLists[src], *prev = NULL;
  while (temp != NULL && temp->vertex != dest) {
    prev = temp;
    temp = temp->next;
  }
  if (temp != NULL) {
    if (prev == NULL) graph->adjLists[src]=temp->next;
    else
     prev->next=temp->next;
    free(temp);
  }
  // for reverse direction
  temp = graph->adjLists[dest], prev = NULL;
  while (temp != NULL && temp->vertex != src) {
    prev = temp;
    temp = temp->next;
  }
  if (temp != NULL) {
    if (prev == NULL) graph->adjLists[dest]=temp->next;
    else
     prev->next=temp->next;
    free(temp);
  }
}

