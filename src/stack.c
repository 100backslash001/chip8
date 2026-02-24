#include "stack.h"

Stack* stack_create(void) {
    Stack* stack = (Stack*)malloc(sizeof(Stack));
    if (stack == NULL) {
        fprintf(stderr, "Failed to allocate memory for Stack\n");
        return NULL;
    }

    stack->top = 0;
    memset(stack->items, 0, sizeof(stack->items));

    return stack;
}

uint16_t stack_pop(Stack* stack) {
    if (stack->top == 0) {
        fprintf(stderr, "Stack underflow\n");
        exit(1);
    }

    stack->top--;
    return stack->items[stack->top];
}

void stack_push(Stack* stack, const uint16_t location) {
    if (stack->top >= STACK_SIZE) {
        fprintf(stderr, "Stack overflow\n");
        exit(1);
    }

    stack->items[stack->top] = location;
    stack->top++;
}
