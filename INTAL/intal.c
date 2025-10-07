#include "intal.h"  // Include our header for consistency (though not strictly needed here)

// Helper: Convert small int to string (for factorial)
char *int_to_string(int n) {
    if (n < 0) return NULL;
    char buf[20];  // Sufficient for int
    sprintf(buf, "%d", n);
    char *str = malloc(strlen(buf) + 1);
    if (str) strcpy(str, buf);
    return str;
}

// Helper: Allocate and initialize from string (e.g., "12345")
intal_t *intal_from_string(const char *str) {
    if (!str || !*str) {
        intal_t *zero = malloc(sizeof(intal_t));
        if (zero) {
            zero->digits = malloc(1 * sizeof(unsigned char));
            zero->digits[0] = 0;
            zero->length = 1;
            zero->is_negative = false;
        }
        return zero;
    }
    
    intal_t *num = malloc(sizeof(intal_t));
    if (!num) return NULL;
    
    bool neg = (*str == '-');
    const char *start = neg ? str + 1 : str;
    int len = strlen(start);
    
    // Skip leading zeros in string
    while (len > 0 && start[len - 1] == '0') len--;
    if (len == 0) len = 1;  // At least "0"
    
    num->length = len;
    num->digits = malloc(num->length * sizeof(unsigned char));
    if (!num->digits) {
        free(num);
        return NULL;
    }
    
    num->is_negative = neg;
    for (int i = 0; i < num->length; i++) {
        num->digits[i] = start[num->length - 1 - i] - '0';
    }
    return num;
}

// Helper: Free the intal
void intal_free(intal_t *num) {
    if (num) {
        free(num->digits);
        free(num);
    }
}

// Helper: Print the intal (for debugging)
void intal_print(const intal_t *num) {
    if (!num || num->length == 0) {
        printf("0");
        return;
    }
    if (num->is_negative) printf("-");
    for (int i = num->length - 1; i >= 0; i--) {
        printf("%d", num->digits[i]);
    }
    printf("\n");
}

// Comparison: Returns 1 if a > b, 0 if equal, -1 if a < b (for non-negative)
int intal_compare(const intal_t *a, const intal_t *b) {
    if (!a && !b) return 0;
    if (!a) return -1;
    if (!b) return 1;
    
    // For non-negative: ignore signs for now
    if (a->is_negative || b->is_negative) {
        fprintf(stderr, "Warning: Comparison assumes non-negative\n");
        return 0;
    }
    
    // Compare lengths
    if (a->length > b->length) return 1;
    if (a->length < b->length) return -1;
    
    // Same length: compare digits (MSB first)
    for (int i = a->length - 1; i >= 0; i--) {
        if (a->digits[i] > b->digits[i]) return 1;
        if (a->digits[i] < b->digits[i]) return -1;
    }
    return 0;
}

// Addition (non-negative)
intal_t *intal_add(const intal_t *a, const intal_t *b) {
    if (!a || !b) return intal_from_string("0");
    
    if (a->is_negative || b->is_negative) {
        fprintf(stderr, "Warning: Addition assumes non-negative\n");
        return intal_from_string("0");
    }
    
    int max_len = (a->length > b->length) ? a->length : b->length;
    intal_t *result = malloc(sizeof(intal_t));
    if (!result) return NULL;
    
    result->digits = malloc((max_len + 1) * sizeof(unsigned char));
    if (!result->digits) {
        free(result);
        return NULL;
    }
    result->is_negative = false;
    result->length = 0;
    
    int carry = 0;
    for (int i = 0; i < max_len || carry; i++) {
        int sum = carry;
        if (i < a->length) sum += a->digits[i];
        if (i < b->length) sum += b->digits[i];
        result->digits[i] = sum % BASE;
        carry = sum / BASE;
        result->length = i + 1;
    }
    
    // Trim leading zeros
    while (result->length > 1 && result->digits[result->length - 1] == 0) {
        result->length--;
    }
    
    return result;
}

// Subtraction (a >= b, non-negative)
intal_t *intal_subtract(const intal_t *a, const intal_t *b) {
    if (!a || !b || intal_compare(a, b) < 0) return intal_from_string("0");
    
    if (a->is_negative || b->is_negative) {
        fprintf(stderr, "Warning: Subtraction assumes non-negative\n");
        return intal_from_string("0");
    }
    
    intal_t *result = malloc(sizeof(intal_t));
    if (!result) return NULL;
    
    result->digits = malloc(a->length * sizeof(unsigned char));
    if (!result->digits) {
        free(result);
        return NULL;
    }
    result->is_negative = false;
    result->length = a->length;
    
    int borrow = 0;
    for (int i = 0; i < a->length; i++) {
        int diff = a->digits[i] - borrow;
        if (i < b->length) diff -= b->digits[i];
        if (diff < 0) {
            diff += BASE;
            borrow = 1;
        } else {
            borrow = 0;
        }
        result->digits[i] = diff;
    }
    
    // Trim leading zeros
    while (result->length > 1 && result->digits[result->length - 1] == 0) {
        result->length--;
    }
    
    return result;
}

// Multiplication (non-negative)
intal_t *intal_multiply(const intal_t *a, const intal_t *b) {
    if (!a || !b || a->length == 0 || b->length == 0) {
        return intal_from_string("0");
    }
    
    if (a->is_negative || b->is_negative) {
        fprintf(stderr, "Warning: Multiplication assumes non-negative\n");
        return intal_from_string("0");
    }
    
    intal_t *result = malloc(sizeof(intal_t));
    if (!result) return NULL;
    
    result->digits = calloc(a->length + b->length, sizeof(unsigned char));
    if (!result->digits) {
        free(result);
        return NULL;
    }
    result->is_negative = false;
    result->length = a->length + b->length;
    
    for (int i = 0; i < a->length; i++) {
        long long carry = 0;
        for (int j = 0; j < b->length || carry; j++) {
            long long prod = result->digits[i + j] +
                             (long long)a->digits[i] * (j < b->length ? b->digits[j] : 0) +
                             carry;
            result->digits[i + j] = prod % BASE;
            carry = prod / BASE;
        }
    }
    
    // Trim leading zeros
    while (result->length > 1 && result->digits[result->length - 1] == 0) {
        result->length--;
    }
    
    return result;
}

// Factorial (n!)
intal_t *intal_factorial(int n) {
    if (n < 0) return NULL;
    if (n == 0 || n == 1) return intal_from_string("1");
    
    intal_t *fact = intal_from_string("1");
    for (int i = 2; i <= n; i++) {
        char *str_i = int_to_string(i);
        intal_t *next = intal_from_string(str_i);
        free(str_i);  // Free the temporary string
        intal_t *temp = intal_multiply(fact, next);
        intal_free(fact);
        intal_free(next);
        fact = temp;
    }
    return fact;
}

// Fibonacci (nth term, 0-based: fib(0)=0, fib(1)=1)
intal_t *intal_fibonacci(int n) {
    if (n < 0) return NULL;
    if (n == 0) return intal_from_string("0");
    if (n == 1) return intal_from_string("1");
    
    intal_t *a = intal_from_string("0");
    intal_t *b = intal_from_string("1");
    for (int i = 2; i <= n; i++) {
        intal_t *temp = intal_add(a, b);
        intal_free(a);
        a = b;
        b = temp;
    }
    intal_free(a);
    return b;
}

/*
 * Commented out to avoid conflicts with test main()
 * Uncomment to run demo: gcc -o intal_demo intal.c -std=c99 && ./intal_demo
 *
int main() {
    // ... (original demo code)
    return 0;
}
*/
