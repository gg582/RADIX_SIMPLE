#include "headers/sortlib.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void radix_sort_generic(void *arr, size_t len, size_t elem_size, size_t key_offset) {
    unsigned char *a = (unsigned char *)arr;
    unsigned char *tmp = malloc(len * elem_size);
    if (!tmp) {
        fprintf(stderr, "Memory allocation failed\n");
        exit(1);
    }

    const int RADIX = 256;
    unsigned int count[RADIX];

    // Iterate over each byte of the key field
    for (size_t shift = 0; shift < sizeof(unsigned int); shift++) {
        memset(count, 0, sizeof(count));

        // Count occurrences of each byte value
        for (size_t i = 0; i < len; i++) {
            unsigned char byte_val = *(a + i * elem_size + key_offset + shift);
            count[byte_val]++;
        }

        // Prefix sum
        for (int i = 1; i < RADIX; i++) count[i] += count[i-1];

        // Stable copy to tmp
        for (ssize_t i = len - 1; i >= 0; i--) {
            unsigned char byte_val = *(a + i * elem_size + key_offset + shift);
            memcpy(tmp + (--count[byte_val]) * elem_size, a + i * elem_size, elem_size);
        }

        // Copy back
        memcpy(a, tmp, len * elem_size);
    }

    free(tmp);
}

