/* Filename: sparse_graph.c
   Type: Graph Algorithm / BFS
   Expected Features: High Pointer Density, Irregular Memory Access
*/

#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

#define NODES 1000

typedef struct Node {
    int id;
    struct Node* next; // Adjacency list
} Node;

typedef struct Graph {
    int num_vertices;
    Node** adj_lists;
    bool* visited;
} Graph;

// Create a new node
Node* create_node(int v) {
    Node* new_node = malloc(sizeof(Node));
    new_node->id = v;
    new_node->next = NULL;
    return new_node;
}

void add_edge(Graph* graph, int src, int dest) {
    // Add edge from src to dest
    Node* new_node = create_node(dest);
    new_node->next = graph->adj_lists[src];
    graph->adj_lists[src] = new_node;
}

// Breadth First Search
void bfs(Graph* graph, int start_vertex) {
    int queue[NODES];
    int front = 0;
    int rear = 0;

    graph->visited[start_vertex] = true;
    queue[rear++] = start_vertex;

    while (front < rear) {
        int current_vertex = queue[front++];
        
        Node* temp = graph->adj_lists[current_vertex];
        while (temp) {
            int adj_vertex = temp->id;
            if (!graph->visited[adj_vertex]) {
                graph->visited[adj_vertex] = true;
                queue[rear++] = adj_vertex;
            }
            temp = temp->next;
        }
    }
}

int main() {
    Graph* graph = malloc(sizeof(Graph));
    graph->num_vertices = NODES;
    graph->adj_lists = malloc(NODES * sizeof(Node*));
    graph->visited = malloc(NODES * sizeof(bool));

    for (int i = 0; i < NODES; i++) {
        graph->adj_lists[i] = NULL;
        graph->visited[i] = false;
    }

    // Build a random sparse graph
    for (int i = 0; i < NODES; i++) {
        add_edge(graph, i, (i + 1) % NODES);
        add_edge(graph, i, (i + 50) % NODES);
    }

    printf("Running Graph Search...\n");
    bfs(graph, 0);
    printf("Done.\n");

    return 0;
}