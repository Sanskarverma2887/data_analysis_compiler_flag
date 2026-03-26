/* Filename: pointer_chase.c
   Type: Memory Bound / Linked List
   Expected Features: High Pointer Access (->), High While Loop Density
*/

#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_NODES 10000000 // Increased size to make the cache misses noticeable

typedef struct Node {
    int payload;
    struct Node* next;
} Node;

// Create a list where nodes are NOT sequential in memory
// This defeats the CPU's hardware prefetcher
Node* create_random_list() {
    Node* nodes = (Node*)malloc(NUM_NODES * sizeof(Node));
    if (!nodes) return NULL;

    // Initialize indices array
    int* indices = (int*)malloc(NUM_NODES * sizeof(int));
    if (!indices) {
        free(nodes);
        return NULL;
    }
    
    for (int i = 0; i < NUM_NODES; i++) indices[i] = i;

    // Shuffle indices to create random memory jumps
    // Fisher-Yates shuffle
    for (int i = NUM_NODES - 1; i > 0; i--) {
        int j = rand() % (i + 1);
        int temp = indices[i];
        indices[i] = indices[j];
        indices[j] = temp;
    }

    // Link them based on shuffled order
    for (int i = 0; i < NUM_NODES - 1; i++) {
        nodes[indices[i]].next = &nodes[indices[i+1]];
        nodes[indices[i]].payload = i;
    }
    nodes[indices[NUM_NODES-1]].next = NULL; // Terminate list

    Node* head = &nodes[indices[0]]; // Save head before freeing indices
    free(indices);
    return head; 
}

int main() {
    srand(time(NULL));
    printf("Building List (this may take a moment)...\n");
    
    Node* head = create_random_list();
    if (!head) {
        printf("Memory allocation failed!\n");
        return 1;
    }
    
    printf("Traversing List...\n");
    
    // Start Timer
    clock_t start = clock();
    
    long long sum = 0;
    Node* current = head;
    
    // The critical loop
    // High latency: current->next requires fetching a new cache line
    while (current != NULL) {
        sum += current->payload;
        current = current->next;
    }

    // Stop Timer
    clock_t end = clock();
    double cpu_time_used = ((double) (end - start)) / CLOCKS_PER_SEC;

    printf("Traversal Complete. Sum: %lld\n", sum);
    printf("Time Taken: %f seconds\n", cpu_time_used);

    // Note: We leak 'nodes' here for simplicity of the test
    // In a real app, you would free the main 'nodes' block.
    
    return 0; // MISSING IN YOUR ORIGINAL
}