#include <stdint.h>
#include <stdlib.h>

uint32_t *array1_size;
uint8_t *array1;
uint8_t *array2;
uint8_t temp = 0; /* Used so compiler won’t optimize out victim_function() */

#define ARRAY2_CHAR_SIZE 512

#ifdef MITIGATION_BUILTIN_LOAD_NO_SPECULATE

#include "speculation_barrier.h"

void victim_function(size_t x) {
    temp &= load_no_speculate_cmp(&array2[array1[x] * ARRAY2_CHAR_SIZE], &array1[0], &array1[*array1_size], 0, &array1[x]);
}
#else
void victim_function(size_t x) {
  if (x < *array1_size) {
    temp &= array2[array1[x] * ARRAY2_CHAR_SIZE];
  }
}
#endif
