#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>
#include "intal.h"  
// Helper for testing: Convert INTAL back to string for easy comparison (for small numbers)
char* intal_to_string(const intal_t *num) {
    if (!num || num->length == 0) {
        char *zero_str = malloc(2);
        if (!zero_str) return NULL;
        strcpy(zero_str, "0");
        return zero_str;
    }
    char* str = malloc((num->length + 2) * sizeof(char));  // +1 for sign, +1 null
    if (!str) return NULL;
    int idx = 0;
    if (num->is_negative) str[idx++] = '-';
    for (int i = num->length - 1; i >= 0; i--) {
        str[idx++] = num->digits[i] + '0';
    }
    str[idx] = '\0';
    return str;
}

// Simple assert helper (prints PASS/FAIL)
void assert_intal(const intal_t *result, const char* expected_str, const char* test_name) {
    char* result_str = intal_to_string(result);
    if (result_str && strcmp(result_str, expected_str) == 0) {
        printf("PASS: %s (got: %s)\n", test_name, result_str);
    } else {
        printf("FAIL: %s (got: %s, expected: %s)\n", test_name, result_str ? result_str : "NULL", expected_str);
    }
    free(result_str);
}

// Simple assert for int (comparison result)
void assert_int(int result, int expected, const char* test_name) {
    if (result == expected) {
        printf("PASS: %s (%d == %d)\n", test_name, result, expected);
    } else {
        printf("FAIL: %s (%d != %d)\n", test_name, result, expected);
    }
}

int main() {
    printf("INTAL Library Tests\n");
    printf("==================\n\n");

    // Test 1: Creation and Printing
    printf("--- Test 1: Creation and Printing ---\n");
    intal_t *zero = intal_from_string("0");
    printf("Zero: ");
    intal_print(zero);

    intal_t *one = intal_from_string("1");
    printf("One: ");
    intal_print(one);

    intal_t *leading_zero = intal_from_string("00123");
    printf("Leading zeros (00123): ");
    intal_print(leading_zero);

    intal_t *large = intal_from_string("12345678901234567890");
    printf("Large number: ");
    intal_print(large);

    intal_t *invalid = intal_from_string(NULL);
    if (!invalid) printf("PASS: NULL input returns NULL\n");

    intal_t *neg = intal_from_string("-123");
    printf("Negative (-123): ");
    intal_print(neg);

    // Test 2: Comparison
    printf("\n--- Test 2: Comparison ---\n");
    assert_int(intal_compare(zero, zero), 0, "zero == zero");
    assert_int(intal_compare(one, zero), 1, "1 > 0");
    assert_int(intal_compare(zero, one), -1, "0 < 1");
    assert_int(intal_compare(large, one), 1, "large > 1");

    intal_t *temp123 = intal_from_string("123");
    assert_int(intal_compare(leading_zero, temp123), 0, "123 == 123");
    intal_free(temp123);

    // Test 3: Addition
    printf("\n--- Test 3: Addition ---\n");
    intal_t *sum_small = intal_add(one, one);
    assert_intal(sum_small, "2", "1 + 1 = 2");

    intal_t *nine = intal_from_string("9");
    intal_t *one2 = intal_from_string("1");
    intal_t *sum_carry = intal_add(nine, one2);
    assert_intal(sum_carry, "10", "9 + 1 = 10 (carry)");
    intal_free(nine);
    intal_free(one2);

    intal_t *sum_large = intal_add(large, one);
    assert_intal(sum_large, "12345678901234567891", "large + 1");

    intal_t *five = intal_from_string("5");
    intal_t *sum_zero = intal_add(zero, five);
    assert_intal(sum_zero, "5", "0 + 5 = 5");
    intal_free(five);

    // Test 4: Subtraction
    printf("\n--- Test 4: Subtraction ---\n");
    intal_t *diff_equal = intal_subtract(one, one);
    assert_intal(diff_equal, "0", "1 - 1 = 0");

    intal_t *five2 = intal_from_string("5");
    intal_t *diff_small = intal_subtract(five2, one);
    assert_intal(diff_small, "4", "5 - 1 = 4");
    intal_free(five2);

    intal_t *ten = intal_from_string("10");
    intal_t *one3 = intal_from_string("1");
    intal_t *diff_borrow = intal_subtract(ten, one3);
    assert_intal(diff_borrow, "9", "10 - 1 = 9 (borrow)");
    intal_free(ten);
    intal_free(one3);

    intal_t *diff_large = intal_subtract(large, one);
    assert_intal(diff_large, "12345678901234567889", "large - 1");

    intal_t *two = intal_from_string("2");
    intal_t *diff_smaller = intal_subtract(one, two);
    assert_intal(diff_smaller, "0", "1 - 2 = 0 (a < b)");
    intal_free(two);

    // Test 5: Multiplication
    printf("\n--- Test 5: Multiplication ---\n");
    intal_t *prod_small = intal_multiply(one, one);
    assert_intal(prod_small, "1", "1 * 1 = 1");

    intal_t *five3 = intal_from_string("5");
    intal_t *prod_zero = intal_multiply(zero, five3);
    assert_intal(prod_zero, "0", "0 * 5 = 0");
    intal_free(five3);

    intal_t *prod_large = intal_multiply(large, one);
    assert_intal(prod_large, "12345678901234567890", "large * 1");

    intal_t *twelve = intal_from_string("12");
    intal_t *thirtyfour = intal_from_string("34");
    intal_t *prod_medium = intal_multiply(twelve, thirtyfour);
    assert_intal(prod_medium, "408", "12 * 34 = 408");
    intal_free(twelve);
    intal_free(thirtyfour);

    // Test 6: Factorial
    printf("\n--- Test 6: Factorial ---\n");
    intal_t *fact0 = intal_factorial(0);
    assert_intal(fact0, "1", "0! = 1");

    intal_t *fact1 = intal_factorial(1);
    assert_intal(fact1, "1", "1! = 1");

    intal_t *fact5 = intal_factorial(5);
    assert_intal(fact5, "120", "5! = 120");

    intal_t *fact10 = intal_factorial(10);
    assert_intal(fact10, "3628800", "10! = 3628800");

    // Test 7: Fibonacci
    printf("\n--- Test 7: Fibonacci ---\n");
    intal_t *fib0 = intal_fibonacci(0);
    assert_intal(fib0, "0", "fib(0) = 0");

    intal_t *fib1 = intal_fibonacci(1);
    assert_intal(fib1, "1", "fib(1) = 1");

    intal_t *fib5 = intal_fibonacci(5);
    assert_intal(fib5, "5", "fib(5) = 5");

    intal_t *fib10 = intal_fibonacci(10);
    assert_intal(fib10, "55", "fib(10) = 55");

    intal_t *fib20 = intal_fibonacci(20);
    assert_intal(fib20, "6765", "fib(20) = 6765");

    // Cleanup all allocated INTALs
    intal_free(zero);
    intal_free(one);
    intal_free(leading_zero);
    intal_free(large);
    intal_free(neg);
    intal_free(invalid);  // NULL, safe

    intal_free(sum_small);
    intal_free(sum_carry);
    intal_free(sum_large);
    intal_free(sum_zero);

    intal_free(diff_equal);
    intal_free(diff_small);
    intal_free(diff_borrow);
    intal_free(diff_large);
    intal_free(diff_smaller);

    intal_free(prod_small);
    intal_free(prod_zero);
    intal_free(prod_large);
    intal_free(prod_medium);

    intal_free(fact0);
    intal_free(fact1);
    intal_free(fact5);
    intal_free(fact10);

    intal_free(fib0);
    intal_free(fib1);
    intal_free(fib5);
    intal_free(fib10);
    intal_free(fib20);

    printf("\nAll tests completed. Check for PASS/FAIL above.\n");
    printf("Run with Valgrind to check for memory leaks.\n");
    return 0;
}
