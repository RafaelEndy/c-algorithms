/**
 * Pilha (Stack) LIFO - Last In, First Out, implementada com vetor.
 * Complexidade: push O(1), pop O(1).
 */

#include <stdbool.h>
#include <stdio.h>

#define STACK_CAPACITY 5

typedef struct {
    int data[STACK_CAPACITY];
    int top; /**< Indice do topo; -1 indica pilha vazia. */
} Stack;

static void stack_init(Stack *stack)
{
    stack->top = -1;
}

static bool stack_is_empty(const Stack *stack)
{
    return stack->top == -1;
}

static bool stack_is_full(const Stack *stack)
{
    return stack->top == STACK_CAPACITY - 1;
}

/**
 * Insere um elemento no topo da pilha.
 * @return true em caso de sucesso, false se a pilha estiver cheia.
 */
static bool stack_push(Stack *stack, int value)
{
    if (stack_is_full(stack)) {
        return false;
    }

    stack->data[++stack->top] = value;
    return true;
}

/**
 * Remove o elemento do topo da pilha.
 * @param out_value  Ponteiro onde o valor removido sera armazenado.
 * @return true em caso de sucesso, false se a pilha estiver vazia.
 */
static bool stack_pop(Stack *stack, int *out_value)
{
    if (stack_is_empty(stack)) {
        return false;
    }

    *out_value = stack->data[stack->top--];
    return true;
}

/**
 * Consulta o elemento do topo sem remove-lo.
 * @return true em caso de sucesso, false se a pilha estiver vazia.
 */
static bool stack_peek(const Stack *stack, int *out_value)
{
    if (stack_is_empty(stack)) {
        return false;
    }

    *out_value = stack->data[stack->top];
    return true;
}

static void stack_print(const Stack *stack)
{
    printf("Pilha (topo -> base): [ ");
    for (int i = stack->top; i >= 0; i--) {
        printf("%d ", stack->data[i]);
    }
    printf("]\n");
}

int main(void)
{
    Stack stack;
    stack_init(&stack);

    printf("=== Pilha LIFO ===\n\n");

    stack_push(&stack, 1);
    stack_push(&stack, 2);
    stack_push(&stack, 3);
    stack_print(&stack);

    int removed;
    if (stack_pop(&stack, &removed)) {
        printf("Removido: %d\n", removed);
    }
    stack_print(&stack);

    stack_push(&stack, 4);
    stack_print(&stack);

    int top;
    if (stack_peek(&stack, &top)) {
        printf("Topo atual: %d\n", top);
    }

    return 0;
}