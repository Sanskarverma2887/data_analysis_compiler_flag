/* Filename: packet_parser.c
   Type: Network Packet Processing
   Expected Features: High Bitwise Density, Packed Structs
*/

#include <stdio.h>
#include <stdint.h>

// Simulated Network Header
typedef struct {
    uint16_t src_port;
    uint16_t dest_port;
    uint32_t seq_num;
    uint32_t ack_num;
    uint16_t flags;
} PacketHeader;

#define FLAG_SYN 0x0002
#define FLAG_ACK 0x0010
#define FLAG_FIN 0x0001

void process_packets(uint8_t* raw_data, int count) {
    int syn_count = 0;
    int ack_count = 0;
    
    for (int i = 0; i < count; i++) {
        // Simulating parsing raw bytes into a struct
        // Heavy bitwise logic to extract fields
        PacketHeader* hdr = (PacketHeader*)(raw_data + (i * sizeof(PacketHeader)));
        
        // Bitwise filtering
        uint16_t f = hdr->flags;
        if ((f & FLAG_SYN) && !(f & FLAG_ACK)) {
            syn_count++;
        } else if (f & FLAG_ACK) {
            ack_count++;
        }
        
        // Checksum simulation (XOR loop)
        uint32_t checksum = 0;
        uint32_t* ptr = (uint32_t*)hdr;
        for(int k=0; k<3; k++) checksum ^= ptr[k];
    }
    
    printf("Analysis: SYN=%d ACK=%d\n", syn_count, ack_count);
}

int main() {
    int num_packets = 10000;
    size_t size = num_packets * sizeof(PacketHeader);
    uint8_t* stream = (uint8_t*)malloc(size);
    
    // Fill with dummy data
    for (size_t i = 0; i < size; i++) stream[i] = (uint8_t)(i % 255);

    process_packets(stream, num_packets);

    free(stream);
    return 0;
}