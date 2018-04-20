/*
 * Author: Xavier Roumegue <xroumegue@gmail.com>
 *
 * v1.0:
 *      - Support for armv7/8 assembly optimization
 *      - Support for safe version
 */
#include <stdint.h>
#include <stdlib.h>

uint32_t *array1_size;
uint8_t *array1;
uint8_t *array2;
uint8_t temp = 0; /* Used so compiler won’t optimize out victim_function() */

#define ARRAY2_CHAR_SIZE 512
#undef USE_C
#ifdef MITIGATION_BUILTIN_LOAD_NO_SPECULATE

#include "speculation_barrier.h"

void victim_function(size_t x) {
    temp &= load_no_speculate_cmp(&array2[array1[x] * ARRAY2_CHAR_SIZE], &array1[0], &array1[*array1_size], 0, &array1[x]);
}
#else
void victim_function(size_t x) {
#if defined __aarch64__ && ! defined USE_C
    asm volatile (
        "ADR X1, array1_size\n\t"
        "ADR X2, array1\n\t"
        "ADR X3, array2\n\t"
        "LDR X3, [X3]\n\t"
        "LDR X2, [X2]\n\t"
        "LDR X1, [X1]\n\t"
        "DSB SY\n\t"
        "LDR W1, [X1]\n\t"
        "CMP X1, X0\n\t"
        "B.LS 1f\n\t"
        "LDRB W0, [X2, X0]\n\t"
        "UBFIZ X0, X0, #9, #8\n\t"
        "LDRB W0, [X3, X0]\n\t"
        "1:\n\t"
        );
#elif defined __arm__ && ! defined USE_C
    asm volatile (
        "LDR R1, =array1_size\n\t"
        "LDR R2, =array1\n\t"
        "LDR R3, =array2\n\t"
        "LDR R3, [R3]\n\t"
        "LDR R2, [R2]\n\t"
        "LDR R1, [R1]\n\t"
        "LDR R1, [R1]\n\t"
        "CMP R1, R0\n\t"
        "BXLS LR\n\t"
        "LDRB R0, [R2, R0]\n\t"
        "LDRB R0, [R3, R0, LSL #9]\n\t"
        "LDR  R3, =temp\n\t"
        "MOV  R2, R3\n\t"
        "LDRB R3, [R3]\n\t"
        "AND  R3, R3, R0\n\t"
        "STRB R3, [R2]\n\t"
        );

#else
  if (x < *array1_size) {
    temp &= array2[array1[x] * ARRAY2_CHAR_SIZE];
  }
#endif
}
#endif
