/**
 * Lista Encadeada Simples (Singly Linked List) - nos conectados por
 * ponteiros, com tamanho dinamico (sem limite pre-definido).
 * Complexidade: insercao no inicio O(1), insercao no final/busca/remocao O(n).
 */

#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>

typedef struct Node {
    int value;
    struct Node *next;
} Node;

/** Aloca e inicializa um novo no. Encerra o programa em falha de alocacao. */
static Node *node_create(int value)
{
    Node *node = malloc(sizeof(Node));
    if (node == NULL) {
        fprintf(stderr, "Erro: falha ao alocar memoria.\n");
        exit(EXIT_FAILURE);
    }

    node->value = value;
    node->next  = NULL;
    return node;
}

/** Insere um valor no inicio da lista. */
static void list_push_front(Node **head, int value)
{
    Node *node = node_create(value);
    node->next = *head;
    *head = node;
}

/** Insere um valor no final da lista. */
static void list_push_back(Node **head, int value)
{
    Node *node = node_create(value);

    if (*head == NULL) {
        *head = node;
        return;
    }

    Node *current = *head;
    while (current->next != NULL) {
        current = current->next;
    }
    current->next = node;
}

/**
 * Remove a primeira ocorrencia de um valor na lista.
 * @return true se o valor foi encontrado e removido, false caso contrario.
 */
static bool list_remove(Node **head, int value)
{
    Node *current  = *head;
    Node *previous = NULL;

    while (current != NULL && current->value != value) {
        previous = current;
        current  = current->next;
    }

    if (current == NULL) {
        return false;
    }

    if (previous == NULL) {
        *head = current->next;
    } else {
        previous->next = current->next;
    }

    free(current);
    return true;
}

static bool list_contains(const Node *head, int value)
{
    for (const Node *current = head; current != NULL; current = current->next) {
        if (current->value == value) {
            return true;
        }
    }
    return false;
}

static void list_print(const Node *head)
{
    printf("Lista: [ ");
    for (const Node *current = head; current != NULL; current = current->next) {
        printf("%d ", current->value);
    }
    printf("]\n");
}

/** Libera todos os nos da lista e zera o ponteiro de cabeca. */
static void list_free(Node **head)
{
    Node *current = *head;
    while (current != NULL) {
        Node *next = current->next;
        free(current);
        current = next;
    }
    *head = NULL;
}

int main(void)
{
    Node *head = NULL;

    printf("=== Lista Encadeada ===\n\n");

    list_push_back(&head, 10);
    list_push_back(&head, 20);
    list_push_back(&head, 30);
    list_print(head);

    list_push_front(&head, 5);
    list_print(head);

    printf("\nContem 20? %s\n", list_contains(head, 20) ? "sim" : "nao");
    printf("Contem 99? %s\n", list_contains(head, 99) ? "sim" : "nao");

    printf("\n");
    if (list_remove(&head, 20)) {
        printf("Valor 20 removido.\n");
    }
    list_print(head);

    list_free(&head);
    return 0;
}