#ifndef SORTLIB_H
#define SORTLIB_H

#include <stddef.h>
#include <stdlib.h>

#ifdef __cplusplus
extern "C" {
#endif

// Generic LSD Radix Sort
// arr: pointer to array or struct array
// len: number of elements
// elem_size: size of one element (struct size or sizeof(type))
// key_offset: offset of key field within element
void radix_sort_generic(void *arr, size_t len, size_t elem_size, size_t key_offset);

// Wrapper macros for convenience
#define radix_sort_array(arr,len) radix_sort_generic(arr, len, sizeof(arr[0]), 0)
#define radix_sort_struct_field(arr,len,field) radix_sort_generic(arr, len, sizeof(arr[0]), offsetof(__typeof__(arr[0]), field))

#ifdef __cplusplus
}
#endif

#endif // SORTLIB_H

