#include <stdio.h>
#include <stdlib.h>

// Structure for adjacency list node
struct AdjListNode {
    int dest;
    struct AdjListNode* next;
};

// Structure for adjacency list
struct AdjList {
    struct AdjListNode* head;
};

// Structure for graph
struct Graph {
    int vertices;
    struct AdjList* array;
    int* visited;
};

// Create a new adjacency list node
struct AdjListNode* createNode(int dest) {
    struct AdjListNode* newNode = (struct AdjListNode*)malloc(sizeof(struct AdjListNode));
    newNode->dest = dest;
    newNode->next = NULL;
    return newNode;
}

// Create a graph with V vertices
struct Graph* createGraph(int vertices) {
    struct Graph* graph = (struct Graph*)malloc(sizeof(struct Graph));
    graph->vertices = vertices;
    graph->array = (struct AdjList*)malloc(vertices * sizeof(struct AdjList));
    graph->visited = (int*)malloc(vertices * sizeof(int));
    
    // Initialize each adjacency list as empty and mark all vertices as not visited
    for (int i = 0; i < vertices; i++) {
        graph->array[i].head = NULL;
        graph->visited[i] = 0;
    }
    
    return graph;
}

// Add an edge to undirected graph
void addEdge(struct Graph* graph, int src, int dest) {
    // Add edge from src to dest
    struct AdjListNode* newNode = createNode(dest);
    newNode->next = graph->array[src].head;
    graph->array[src].head = newNode;
    
    // Since graph is undirected, add edge from dest to src also
    newNode = createNode(src);
    newNode->next = graph->array[dest].head;
    graph->array[dest].head = newNode;
}

// DFS recursive function
void DFS(struct Graph* graph, int vertex) {
    // Mark the current vertex as visited
    graph->visited[vertex] = 1;
    printf("%d ", vertex);
    
    // Recur for all vertices adjacent to this vertex
    struct AdjListNode* temp = graph->array[vertex].head;
    while (temp != NULL) {
        int adjVertex = temp->dest;
        if (!graph->visited[adjVertex]) {
            DFS(graph, adjVertex);
        }
        temp = temp->next;
    }
}

// Utility function to perform DFS from all unvisited nodes (for disconnected graphs)
void DFSDisconnected(struct Graph* graph) {
    printf("DFS Traversal: ");
    for (int i = 0; i < graph->vertices; i++) {
        if (!graph->visited[i]) {
            DFS(graph, i);
        }
    }
    printf("\n");
}

// Reset visited array for multiple DFS calls
void resetVisited(struct Graph* graph) {
    for (int i = 0; i < graph->vertices; i++) {
        graph->visited[i] = 0;
    }
}

// Free memory
void freeGraph(struct Graph* graph) {
    for (int i = 0; i < graph->vertices; i++) {
        struct AdjListNode* temp = graph->array[i].head;
        while (temp != NULL) {
            struct AdjListNode* toDelete = temp;
            temp = temp->next;
            free(toDelete);
        }
    }
    free(graph->array);
    free(graph->visited);
    free(graph);
}

// Main function to test DFS
int main() {
    int vertices = 6;
    struct Graph* graph = createGraph(vertices);
    
    // Add edges
    addEdge(graph, 0, 1);
    addEdge(graph, 0, 2);
    addEdge(graph, 1, 3);
    addEdge(graph, 2, 4);
    addEdge(graph, 3, 5);
    addEdge(graph, 4, 5);
    
    printf("Graph with %d vertices created.\n", vertices);
    printf("Adjacency List Representation:\n");
    
    // Print adjacency list
    for (int i = 0; i < vertices; i++) {
        printf("Vertex %d: ", i);
        struct AdjListNode* temp = graph->array[i].head;
        while (temp != NULL) {
            printf("%d -> ", temp->dest);
            temp = temp->next;
        }
        printf("NULL\n");
    }
    
    // Perform DFS starting from vertex 0
    printf("\nDFS starting from vertex 0: ");
    resetVisited(graph);
    DFS(graph, 0);
    printf("\n");
    
    // Perform DFS for disconnected graph
    resetVisited(graph);
    DFSDisconnected(graph);
    
    freeGraph(graph);
    return 0;
}
