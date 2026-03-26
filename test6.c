/* Filename: instruction_decoder.c
   Type: State Machine / Switch-Case Heavy
   Expected Features: High CCN, Low Nesting Depth
*/

#include <stdio.h>

typedef enum {
    OP_ADD, OP_SUB, OP_MUL, OP_DIV, OP_MOV, OP_JMP, OP_CMP, OP_RET,
    OP_NOP, OP_XOR, OP_AND, OP_OR, OP_NOT, OP_SHL, OP_SHR, OP_HALT
} OpCode;

int cpu_emulate(OpCode op, int regA, int regB) {
    // This switch statement creates high cyclomatic complexity
    // without deep nesting.
    switch(op) {
        case OP_ADD: return regA + regB;
        case OP_SUB: return regA - regB;
        case OP_MUL: return regA * regB;
        case OP_DIV: return (regB != 0) ? (regA / regB) : 0;
        case OP_MOV: return regB;
        case OP_JMP: return regB; // Simulate jumping to address in B
        case OP_CMP: return (regA == regB) ? 1 : 0;
        case OP_RET: return regA;
        case OP_NOP: return 0;
        case OP_XOR: return regA ^ regB;
        case OP_AND: return regA & regB;
        case OP_OR:  return regA | regB;
        case OP_NOT: return ~regA;
        case OP_SHL: return regA << 1;
        case OP_SHR: return regA >> 1;
        case OP_HALT: return -1;
        default: return 0;
    }
}

int main() {
    int r1 = 10, r2 = 20;
    int sum = 0;
    
    // Simulate an instruction stream
    OpCode prog[] = {OP_ADD, OP_MUL, OP_SUB, OP_XOR, OP_MOV, OP_SHL, OP_CMP, OP_HALT};
    
    for(int i=0; i<8; i++) {
        int res = cpu_emulate(prog[i], r1, r2);
        sum += res;
        r1 = res; // Data dependency
    }
    
    printf("Emulation Result: %d\n", sum);
    return 0;
}