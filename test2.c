/* Filename: logic_parser.c
   Type: State Machine / Logic Intensive
   Expected Features: High Cyclomatic Complexity (CCN), High Nesting Depth
*/

#include <stdio.h>
#include <string.h>

// A function with high Cyclomatic Complexity
void complex_state_machine(int input, int mode, char* status) {
    if (mode == 0) {
        if (input < 10) {
            strcpy(status, "Low-Zero");
        } else if (input < 50) {
            if (input % 2 == 0) {
                strcpy(status, "Mid-Even-Zero");
            } else {
                strcpy(status, "Mid-Odd-Zero");
            }
        } else {
            strcpy(status, "High-Zero");
        }
    } else if (mode == 1) {
        switch (input) {
            case 1:
                strcpy(status, "Start");
                break;
            case 2:
                if (strlen(status) > 0) strcpy(status, "Processing");
                else strcpy(status, "Error");
                break;
            case 3:
                strcpy(status, "Stop");
                break;
            default:
                // Deep nesting
                if (input > 100) {
                    if (input < 200) {
                         strcpy(status, "Outlier-Low");
                    } else {
                         strcpy(status, "Outlier-High");
                    }
                } else {
                    strcpy(status, "Unknown");
                }
                break;
        }
    } else {
        // More branching logic
        for (int i = 0; i < 5; i++) {
            if (input == i) {
                strcpy(status, "Found");
                return; 
            }
        }
        strcpy(status, "Invalid Mode");
    }
}

int main() {
    char buffer[50];
    
    // Iterative calls to simulate workload
    for(int i=0; i<1000; i++) {
        complex_state_machine(i % 150, i % 3, buffer);
    }
    
    printf("Final Status: %s\n", buffer);
    return 0;
}