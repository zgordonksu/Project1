#include <stdio.h>
#include <stdint.h>
// I changed most manipulations from the example to use pointers instead of returning values
void SetBit(uint64_t *value, int position) {
    // From Listing 2
    if (position < 0 || position >= 64) return;
    *value = *value | (1ULL << position);
}

void ClearBit(uint64_t *value, int position) {
    if (position < 0 || position >= 64) return;
    *value = *value &  ~(1ULL << position);
}

void ToggleBit(uint64_t *value, int position) {
    if (position < 0 || position >= 64) return;
    *value =  *value ^ (1ULL << position);
}

int GetBit(uint64_t value, int position) {
    // Implement -1 detection in code
    if (position < 0 || position >= 64) return -1;
    return (value >> position) & 1ULL;
}

int CountBits(uint64_t value) {
    int bits = 0;
    
    // Runs until value = 0
    while (value) {
        bits += value & 1;
        value = value >> 1;
    }
    
    return bits;
}

void ShiftLeft(uint64_t *value, int positions) {
	if (positions <= 0 || positions >= 64) return;
    *value = *value << positions;
}

void ShiftRight(uint64_t *value, int positions) {
	if (positions <= 0 || positions >= 64) return;
    *value = *value >> positions;
}

void PrintBinary(uint64_t value) {
    for (int i = 63; i >= 0; i--) {
        printf("%d", (int)(value >> i) & 1);
        if (i % 4 == 0 && i != 0) printf(" ");
    }
    printf("\n");
}

void PrintHex(uint64_t value) {
	for (int i = 7; i >= 0; i--) {
		// Get the byte
		uint8_t byte = (value >> (i * 8)) & 0b11111111;
		// Print the byte as a hex value
		printf("%02X", byte);
	}
	printf("\n");
}
