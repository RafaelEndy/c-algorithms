/**
 * Tabela Hash com tratamento de colisao por encadeamento (separate chaining):
 * cada bucket guarda uma lista encadeada de pares chave-valor.
 * Complexidade media: insercao, busca e remocao O(1).
 */

#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define TABLE_SIZE 10
#define MAX_KEY_LEN 50

typedef struct HashNode {
    char key[MAX_KEY_LEN];
    int  value;
    struct HashNode *next;
} HashNode;

typedef struct {
    HashNode *buckets[TABLE_SIZE];
} HashTable;

static void hash_table_init(HashTable *table)
{
    for (int i = 0; i < TABLE_SIZE; i++) {
        table->buckets[i] = NULL;
    }
}

/** Funcao hash simples: soma dos codigos ASCII da chave, modulo o tamanho da tabela. */
static unsigned int hash_function(const char *key)
{
    unsigned int sum = 0;
    for (const char *c = key; *c != '\0'; c++) {
        sum += (unsigned char)(*c);
    }
    return sum % TABLE_SIZE;
}

/** Insere um par chave-valor, ou atualiza o valor se a chave ja existir. */
static void hash_table_put(HashTable *table, const char *key, int value)
{
    unsigned int index = hash_function(key);

    for (HashNode *node = table->buckets[index]; node != NULL; node = node->next) {
        if (strcmp(node->key, key) == 0) {
            node->value = value;
            return;
        }
    }

    HashNode *node = malloc(sizeof(HashNode));
    if (node == NULL) {
        fprintf(stderr, "Erro: falha ao alocar memoria.\n");
        exit(EXIT_FAILURE);
    }

    strncpy(node->key, key, MAX_KEY_LEN - 1);
    node->key[MAX_KEY_LEN - 1] = '\0';
    node->value = value;
    node->next  = table->buckets[index];
    table->buckets[index] = node;
}

/**
 * Busca o valor associado a uma chave.
 * @param out_value  Ponteiro onde o valor encontrado sera armazenado.
 * @return true se a chave foi encontrada, false caso contrario.
 */
static bool hash_table_get(const HashTable *table, const char *key, int *out_value)
{
    unsigned int index = hash_function(key);

    for (HashNode *node = table->buckets[index]; node != NULL; node = node->next) {
        if (strcmp(node->key, key) == 0) {
            *out_value = node->value;
            return true;
        }
    }
    return false;
}

/** Remove um par chave-valor da tabela. @return true se removido com sucesso. */
static bool hash_table_remove(HashTable *table, const char *key)
{
    unsigned int index = hash_function(key);
    HashNode *current  = table->buckets[index];
    HashNode *previous = NULL;

    while (current != NULL && strcmp(current->key, key) != 0) {
        previous = current;
        current  = current->next;
    }

    if (current == NULL) {
        return false;
    }

    if (previous == NULL) {
        table->buckets[index] = current->next;
    } else {
        previous->next = current->next;
    }

    free(current);
    return true;
}

static void hash_table_print(const HashTable *table)
{
    printf("--- Conteudo da Tabela Hash ---\n");
    for (int i = 0; i < TABLE_SIZE; i++) {
        printf("[%d]: ", i);
        for (HashNode *node = table->buckets[i]; node != NULL; node = node->next) {
            printf("(%s: %d) -> ", node->key, node->value);
        }
        printf("NULL\n");
    }
}

static void hash_table_free(HashTable *table)
{
    for (int i = 0; i < TABLE_SIZE; i++) {
        HashNode *current = table->buckets[i];
        while (current != NULL) {
            HashNode *next = current->next;
            free(current);
            current = next;
        }
        table->buckets[i] = NULL;
    }
}

int main(void)
{
    HashTable table;
    hash_table_init(&table);

    printf("=== Tabela Hash ===\n\n");

    hash_table_put(&table, "maca", 5);
    hash_table_put(&table, "banana", 12);
    hash_table_put(&table, "uva", 30);
    hash_table_put(&table, "manga", 7);
    hash_table_print(&table);

    int value;
    if (hash_table_get(&table, "banana", &value)) {
        printf("\n'banana' encontrada com valor %d\n", value);
    }

    printf("\n");
    if (hash_table_remove(&table, "uva")) {
        printf("'uva' removida.\n");
    }
    hash_table_print(&table);

    hash_table_free(&table);
    return 0;
}