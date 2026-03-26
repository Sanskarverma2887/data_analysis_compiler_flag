/* Filename: io_logger.c
   Type: I/O Bound / System Logging
   Expected Features: High Standard Lib Calls, Low Math
*/

#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define LOG_ENTRIES 50000

void write_logs(const char* filename) {
    FILE* fp = fopen(filename, "w");
    if (!fp) {
        perror("File open failed");
        return;
    }

    // High I/O density loop
    for (int i = 0; i < LOG_ENTRIES; i++) {
        // Complex formatting but minimal computation
        fprintf(fp, "[LOG %05d] timestamp=%ld status=%s code=%d\n", 
                i, time(NULL), (i % 2 == 0 ? "OK" : "WARN"), rand() % 100);
    }

    fclose(fp);
}

int main() {
    srand(time(NULL));
    printf("Starting I/O Benchmark...\n");
    
    write_logs("test_log.txt");
    
    printf("Logs written.\n");
    remove("test_log.txt"); // Cleanup
    return 0;
}