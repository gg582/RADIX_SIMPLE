#include "sortlib.h"
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

typedef struct {
    unsigned int id;
    unsigned int value;
} Item;

int main() {
    size_t len = 1000000;

    // --- Example 1: struct array sort ---
    Item *arr = malloc(sizeof(Item) * len);
    if(!arr) return 1;

    srand(time(NULL));
    for(size_t i = 0; i < len; i++){
        arr[i].id = i;
        arr[i].value = rand() % 1000000;
    }

    // Sort struct by 'value' field
    radix_sort_struct_field(arr, len, value);

    printf("Struct array first 20:\n");
    for(size_t i=0;i<20;i++)
        printf("ID: %u, Value: %u\n", arr[i].id, arr[i].value);

    free(arr);

    // --- Example 2: plain array sort ---
    unsigned int *arr2 = malloc(sizeof(unsigned int) * len);
    for(size_t i = 0; i < len; i++) arr2[i] = rand() % 1000000;

    radix_sort_array(arr2, len);

    printf("Plain array first 20:\n");
    for(size_t i=0;i<20;i++)
        printf("%u ", arr2[i]);
    printf("\n");

    free(arr2);
    return 0;
}

