#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>

#define MAX 7

typedef struct Node {
  int vertex;
  struct Node *next;
} Node;

typedef struct Graph {
  int numVertices;
  int adjMatrix[MAX][MAX]; // Adjacency Matrix
  Node *adjLists[MAX];     // Adjacency List
} Graph;

int queue[MAX];
int front = -1, rear = -1;

void enqueue(int v) {
  if (rear == MAX - 1)
    return;
  if (front == -1)
    front = 0;
  queue[++rear] = v;
}

int dequeue() {
  if (front == -1 || front > rear)
    return -1;
  return queue[front++];
}

Node *createNode(int v) {
  Node *newNode = malloc(sizeof(Node));
  newNode->vertex = v;
  newNode->next = NULL;
  return newNode;
}

Graph *createGraph(int vertices) {
  Graph *graph = malloc(sizeof(Graph));
  graph->numVertices = vertices;

  for (int i = 0; i < MAX; i++) {
    graph->adjLists[i] = NULL;
    for (int j = 0; j < MAX; j++) {
      graph->adjMatrix[i][j] = 0;
    }
  }
  return graph;
}

void addEdge(Graph *graph, int src, int dest) {
  if (src >= graph->numVertices || dest >= graph->numVertices) {
    printf("Invalid vertex index.\n");
    return;
  }
  // Matrix update
  graph->adjMatrix[src][dest] = 1;
  graph->adjMatrix[dest][src] = 1; // For undirected graph

  // List update (Add to head for O(1) insertion)
  Node *newNode = createNode(dest);
  newNode->next = graph->adjLists[src];
  graph->adjLists[src] = newNode;

  newNode = createNode(src);
  newNode->next = graph->adjLists[dest];
  graph->adjLists[dest] = newNode;
}

void addVertex(Graph *graph) {
  if (graph->numVertices >= MAX) {
    printf("Maximum vertex limit reached.\n");
    return;
  }
  graph->numVertices++;
  printf("Vertex %d added.\n", graph->numVertices - 1);
}

void removeEdge(Graph *graph, int src, int dest) {
  if (src >= graph->numVertices || dest >= graph->numVertices)
    return;

  // Matrix update
  graph->adjMatrix[src][dest] = 0;
  graph->adjMatrix[dest][src] = 0;

  // List update
  for (int i = 0; i < 2; i++) {
    int s = (i == 0) ? src : dest;
    int d = (i == 0) ? dest : src;
    Node *temp = graph->adjLists[s], *prev = NULL;

    while (temp != NULL && temp->vertex != d) {
      prev = temp;
      temp = temp->next;
    }
    if (temp != NULL) {
      if (prev == NULL)
        graph->adjLists[s] = temp->next;
      else
        prev->next = temp->next;
      free(temp);
    }
  }
}

void removeVertex(Graph *graph, int v) {
  if (v >= graph->numVertices)
    return;

  // Remove all edges associated with v in Matrix and Lists
  for (int i = 0; i < graph->numVertices; i++) {
    if (graph->adjMatrix[v][i] == 1) {
      removeEdge(graph, v, i);
    }
  }

  // Shift Matrix rows and columns to fill the gap
  for (int i = v; i < graph->numVertices - 1; i++) {
    for (int j = 0; j < graph->numVertices; j++)
      graph->adjMatrix[i][j] = graph->adjMatrix[i + 1][j];
  }
  for (int i = 0; i < graph->numVertices; i++) {
    for (int j = v; j < graph->numVertices - 1; j++)
      graph->adjMatrix[i][j] = graph->adjMatrix[i][j + 1];
  }

  // Shift AdjList array and update internal vertex references
  free(graph->adjLists[v]);
  for (int i = v; i < graph->numVertices - 1; i++) {
    graph->adjLists[i] = graph->adjLists[i + 1];
  }
  graph->adjLists[graph->numVertices - 1] = NULL;
  graph->numVertices--;

  // Re-adjust vertex values in the linked lists
  for (int i = 0; i < graph->numVertices; i++) {
    Node *temp = graph->adjLists[i];
    while (temp != NULL) {
      if (temp->vertex > v)
        temp->vertex--;
      temp = temp->next;
    }
  }
  printf("Vertex %d deleted and indices shifted.\n", v);
}

void BFS(Graph *graph, int start) {
  bool visited[MAX] = {false};
  front = rear = -1;

  printf("BFS Traversal: ");
  visited[start] = true;
  enqueue(start);

  while (front <= rear && front != -1) {
    int curr = dequeue();
    printf("%d ", curr);

    for (int i = 0; i < graph->numVertices; i++) {
      if (graph->adjMatrix[curr][i] == 1 && !visited[i]) {
        visited[i] = true;
        enqueue(i);
      }
    }
  }
  printf("\n");
}

void DFSUtil(Graph *graph, int v, bool visited[]) {
  visited[v] = true;
  printf("%d ", v);

  Node *temp = graph->adjLists[v];
  while (temp != NULL) {
    if (!visited[temp->vertex]) {
      DFSUtil(graph, temp->vertex, visited);
    }
    temp = temp->next;
  }
}

void DFS(Graph *graph, int start) {
  bool visited[MAX] = {false};
  printf("DFS Traversal: ");
  DFSUtil(graph, start, visited);
  printf("\n");
}

void display(Graph *graph) {
  printf("\nAdjacency Matrix:\n");
  for (int i = 0; i < graph->numVertices; i++) {
    for (int j = 0; j < graph->numVertices; j++)
      printf("%d ", graph->adjMatrix[i][j]);
    printf("\n");
  }

  printf("\nAdjacency List:\n");
  for (int i = 0; i < graph->numVertices; i++) {
    Node *temp = graph->adjLists[i];
    printf("[%d]: ", i);
    while (temp) {
      printf("%d -> ", temp->vertex);
      temp = temp->next;
    }
    printf("NULL\n");
  }
}

int main() {
  int n, choice, u, v;
  printf("Enter initial number of vertices: ");
  scanf("%d", &n);

  Graph *graph = createGraph(n);

  while (1) {
    printf("\n--- Graph Operations ---");
    printf("\n1. Add Edge\n2. Add Vertex\n3. Remove Edge\n4. Remove Vertex\n5. "
           "BFS\n6. DFS\n7. Display\n8. Exit\nChoice: ");
    scanf("%d", &choice);

    switch (choice) {
    case 1:
      printf("Enter source and destination: ");
      scanf("%d %d", &u, &v);
      addEdge(graph, u, v);
      break;
    case 2:
      addVertex(graph);
      break;
    case 3:
      printf("Enter source and destination: ");
      scanf("%d %d", &u, &v);
      removeEdge(graph, u, v);
      break;
    case 4:
      printf("Enter vertex to delete: ");
      scanf("%d", &u);
      removeVertex(graph, u);
      break;
    case 5:
      printf("Enter start vertex: ");
      scanf("%d", &u);
      BFS(graph, u);
      break;
    case 6:
      printf("Enter start vertex: ");
      scanf("%d", &u);
      DFS(graph, u);
      break;
    case 7:
      display(graph);
      break;
    case 8:
      exit(0);
    default:
      printf("Invalid choice!\n");
    }
  }
  return 0;
}