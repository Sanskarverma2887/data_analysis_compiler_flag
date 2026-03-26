/* Filename: text_processor.c
   Type: String/Memory Manipulation
   Expected Features: High Pointer Usage, Low Float Density, Standard Lib Calls
*/

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define BUFFER_SIZE 1024

// A utility function typical in embedded text parsing
char* duplicate_and_reverse(const char* input) {
    if (!input) return NULL;
    
    size_t len = strlen(input);
    char* reversed = (char*)malloc(len + 1);
    
    if (!reversed) return NULL;

    // Pointer arithmetic logic (often harder to vectorize)
    const char* src = input + len - 1;
    char* dest = reversed;
    
    while (len > 0) {
        *dest++ = *src--;
        len--;
    }
    *dest = '\0';
    
    return reversed;
}

void process_buffer(char* buffer) {
    // Standard library heavy operations
    // -Os prevents inlining these to save space
    if (strstr(buffer, "ERROR")) {
        printf("Log: Error detected\n");
    } else {
        char* temp = duplicate_and_reverse(buffer);
        if (temp) {
            printf("Processed: %s\n", temp);
            free(temp);
        }
    }
    memset(buffer, 0, BUFFER_SIZE);
}

int main() {
    char* data = (char*)malloc(BUFFER_SIZE);
    if (!data) return 1;

    // Simulate reading config or log data
    strcpy(data, "System Status: OK. Connection: Stable.");
    process_buffer(data);

    strcpy(data, "System Status: ERROR. Connection: Lost.");
    process_buffer(data);

    free(data);
    return 0;
}