#include <stdio.h>
#include <stdint.h>
#ifndef BITSTUFF_H
#define BITSTUFF_H

void SetBit(uint64_t *value, int position);
void ClearBit(uint64_t *value, int position);
void ToggleBit(uint64_t *value, int position);
int GetBit(uint64_t value, int position);
int CountBits(uint64_t value);
void ShiftLeft(uint64_t *value, int positions);
void ShiftRight(uint64_t *value, int positions);
void PrintBinary(uint64_t value);
void PrintHex(uint64_t value);

#endif
