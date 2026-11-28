#ifndef BINARY_UTILS_H
#define BINARY_UTILS_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

bool uint_to_binary(uint64_t value, size_t bit_count, char* output, size_t output_size);

bool uint_to_hex(uint64_t value, char* output, size_t output_size);

bool get_bit(uint64_t value, size_t bit_position, unsigned int* bit);

#endif