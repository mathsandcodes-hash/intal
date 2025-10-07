#ifndef INTAL_H
#define INTAL_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

// Base for digits (10 for simplicity; use 1000000000 for efficiency with larger types)
#define BASE 10

typedef struct {
    unsigned char *digits;  // Array of digits (least significant first)
    int length;             // Number of digits
    bool is_negative;       // Sign flag (false for non-negative)
} intal_t;

// Function prototypes (all from intal.c)
char *int_to_string(int n);  // Internal helper
intal_t *intal_from_string(const char *str);
void intal_free(intal_t *num);
void intal_print(const intal_t *num);
int intal_compare(const intal_t *a, const intal_t *b);
intal_t *intal_add(const intal_t *a, const intal_t *b);
intal_t *intal_subtract(const intal_t *a, const intal_t *b);
intal_t *intal_multiply(const intal_t *a, const intal_t *b);
intal_t *intal_factorial(int n);
intal_t *intal_fibonacci(int n);

#endif  // INTAL_H
