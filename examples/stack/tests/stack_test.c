/*
 * Standalone unit tests for the Stack ADT.
 *
 * Build from examples/stack with:
 *   mkdir -p bin
 *   cc -std=c99 -Wall -Wextra -Wpedantic -Isrc \
 *      tests/test_stack.c src/stack.c -o bin/test_stack
 *   ./bin/test_stack
 */

#include <stdio.h>
#include <stdlib.h>

#include "stack.h"

static unsigned int checks_run;

/* Unlike assert(), ASSERT is not disabled when NDEBUG is defined. */
#define ASSERT(condition)                                               \
    do {                                                                \
        ++checks_run;                                                   \
        if (!(condition)) {                                             \
            fprintf(stderr, "FAIL %s:%d: %s\n", __FILE__, __LINE__,     \
                    #condition);                                        \
            exit(EXIT_FAILURE);                                         \
        }                                                               \
    } while (0)

static void test_new_stack_is_empty(void) {
    Stack stack = stack_create();

    ASSERT(stack != NULL);
    ASSERT(stack_is_empty(stack));
    ASSERT(stack_size(stack) == 0);
    ASSERT(!stack_is_full(stack));

    /* Emptying an already-empty stack must be harmless and idempotent. */
    stack_make_empty(stack);
    stack_make_empty(stack);
    ASSERT(stack_is_empty(stack));
    ASSERT(stack_size(stack) == 0);

    stack_destroy(stack);
}

static void test_push_pop_lifo_and_size(void) {
    Stack stack = stack_create();
    int first = 10;
    int second = 20;
    int third = 30;

    stack_push(stack, &first);
    ASSERT(!stack_is_empty(stack));
    ASSERT(stack_size(stack) == 1);

    stack_push(stack, &second);
    stack_push(stack, &third);
    ASSERT(stack_size(stack) == 3);

    /* A stack must return elements in last-in, first-out order. */
    ASSERT(stack_pop(stack) == &third);
    ASSERT(stack_size(stack) == 2);
    ASSERT(stack_pop(stack) == &second);
    ASSERT(stack_size(stack) == 1);
    ASSERT(stack_pop(stack) == &first);
    ASSERT(stack_size(stack) == 0);
    ASSERT(stack_is_empty(stack));

    stack_destroy(stack);
}

static void test_null_is_a_valid_payload(void) {
    Stack stack = stack_create();

    stack_push(stack, NULL);
    ASSERT(!stack_is_empty(stack));
    ASSERT(stack_size(stack) == 1);

    /* The size/empty checks distinguish a stored NULL from an empty stack. */
    ASSERT(stack_pop(stack) == NULL);
    ASSERT(stack_is_empty(stack));
    ASSERT(stack_size(stack) == 0);

    stack_destroy(stack);
}

static void test_stacks_are_independent(void) {
    Stack left = stack_create();
    Stack right = stack_create();
    int a = 1;
    int b = 2;

    stack_push(left, &a);
    stack_push(right, &b);

    ASSERT(stack_size(left) == 1);
    ASSERT(stack_size(right) == 1);
    ASSERT(stack_pop(left) == &a);
    ASSERT(stack_is_empty(left));
    ASSERT(!stack_is_empty(right));
    ASSERT(stack_pop(right) == &b);
    ASSERT(stack_is_empty(right));

    stack_destroy(left);
    stack_destroy(right);
}

static void test_make_empty_and_reuse(void) {
    Stack stack = stack_create();
    int *first = malloc(sizeof(*first));
    int *second = malloc(sizeof(*second));
    int replacement = 99;

    ASSERT(first != NULL);
    ASSERT(second != NULL);
    *first = 11;
    *second = 22;

    stack_push(stack, first);
    stack_push(stack, second);
    ASSERT(stack_size(stack) == 2);

    stack_make_empty(stack);
    ASSERT(stack_is_empty(stack));
    ASSERT(stack_size(stack) == 0);

    /* stack_make_empty() releases nodes, not the caller-owned payloads. */
    ASSERT(*first == 11);
    ASSERT(*second == 22);
    free(first);
    free(second);

    /* The same stack can be used again after being emptied. */
    stack_push(stack, &replacement);
    ASSERT(stack_size(stack) == 1);
    ASSERT(stack_pop(stack) == &replacement);
    ASSERT(stack_is_empty(stack));

    stack_destroy(stack);
}

static void test_destroy_does_not_free_payload(void) {
    Stack stack = stack_create();
    int *payload = malloc(sizeof(*payload));

    ASSERT(payload != NULL);
    *payload = 73;
    stack_push(stack, payload);

    /* The caller retains ownership of payload after stack destruction. */
    stack_destroy(stack);
    ASSERT(*payload == 73);
    free(payload);
}

static void test_many_elements(void) {
    enum { ELEMENT_COUNT = 4096 };
    Stack stack = stack_create();
    int values[ELEMENT_COUNT];
    int i;

    for (i = 0; i < ELEMENT_COUNT; ++i) {
        values[i] = i;
        stack_push(stack, &values[i]);
    }

    ASSERT(stack_size(stack) == ELEMENT_COUNT);
    ASSERT(!stack_is_empty(stack));
    ASSERT(!stack_is_full(stack));

    for (i = ELEMENT_COUNT - 1; i >= 0; --i) {
        int *value = stack_pop(stack);
        ASSERT(value == &values[i]);
        ASSERT(*value == i);
    }

    ASSERT(stack_is_empty(stack));
    ASSERT(stack_size(stack) == 0);
    stack_destroy(stack);
}

int main(void) {
    test_new_stack_is_empty();
    test_push_pop_lifo_and_size();
    test_null_is_a_valid_payload();
    test_stacks_are_independent();
    test_make_empty_and_reuse();
    test_destroy_does_not_free_payload();
    test_many_elements();

    printf("All stack tests passed (%u checks).\n", checks_run);
    return EXIT_SUCCESS;
}
