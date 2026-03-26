/* Filename: crypto_hasher.c
   Type: Bitwise Intensive / Cryptography
   Expected Features: High Bitwise Op Density, Moderate Loop Density
*/

#include <stdio.h>
#include <stdint.h>
#include <string.h>

// Rotate functions are critical in crypto and often optimized by compilers
#define ROTLEFT(a,b) (((a) << (b)) | ((a) >> (32-(b))))
#define ROTRIGHT(a,b) (((a) >> (b)) | ((a) << (32-(b))))

void transform_block(uint32_t state[4], const uint8_t data[64]) {
    uint32_t a = state[0];
    uint32_t b = state[1];
    uint32_t c = state[2];
    uint32_t d = state[3];
    uint32_t m[16];

    // Decoding data into 32-bit words
    for (int i = 0; i < 16; ++i) {
        m[i] = (data[i*4]) | (data[i*4+1] << 8) | (data[i*4+2] << 16) | (data[i*4+3] << 24);
    }

    // Unrolling intensive bitwise mixing
    // -O3 will often vectorize this if possible
    for (int i = 0; i < 64; ++i) {
        uint32_t t = a + b + (c ^ d) + m[i % 16];
        a = d;
        d = c;
        c = b;
        b = ROTLEFT(t, 7);
        
        // Additional mixing
        a ^= ROTRIGHT(c, 12);
        b += (d & a);
    }

    state[0] += a;
    state[1] += b;
    state[2] += c;
    state[3] += d;
}

int main() {
    uint32_t state[4] = {0x67452301, 0xEFCDAB89, 0x98BADCFE, 0x10325476};
    uint8_t data[64];
    
    // Simulate a payload
    memset(data, 0xAA, 64);

    // Run a heavy workload to make optimization measurable
    for(int i=0; i < 100000; i++) {
        transform_block(state, data);
        data[0]++; // Change input slightly
    }

    printf("Hash State: %08x %08x %08x %08x\n", state[0], state[1], state[2], state[3]);
    return 0;
}