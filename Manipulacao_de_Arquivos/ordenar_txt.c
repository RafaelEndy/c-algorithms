/**
 * Le nomes de um arquivo .txt (um por linha), ordena alfabeticamente
 * com Insertion Sort + strcmp e grava o resultado em um novo arquivo.
 * Uso: gcc 12_ordenar_txt.c -o ordenar_txt && ./ordenar_txt
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_NAMES 100
#define MAX_NAME_LEN 100

#define INPUT_FILE  "nomes.txt"
#define OUTPUT_FILE "nomes_ordenados.txt"

/** Remove o(s) caractere(s) de quebra de linha ("\n" ou "\r\n") do final da string. */
static void strip_newline(char *text)
{
    size_t len = strlen(text);
    if (len > 0 && text[len - 1] == '\n') {
        text[--len] = '\0';
    }
    if (len > 0 && text[len - 1] == '\r') {
        text[len - 1] = '\0';
    }
}

/** Cria um arquivo de exemplo caso o arquivo de entrada ainda nao exista. */
static void ensure_sample_file_exists(const char *path)
{
    FILE *file = fopen(path, "r");
    if (file != NULL) {
        fclose(file);
        return;
    }

    printf("Arquivo '%s' nao encontrado. Criando arquivo de exemplo...\n", path);

    file = fopen(path, "w");
    if (file == NULL) {
        fprintf(stderr, "Erro: nao foi possivel criar o arquivo de exemplo.\n");
        exit(EXIT_FAILURE);
    }

    static const char *sample_names[] = {
        "Carlos", "Ana", "Fernanda", "Bruno", "Eduardo", "Daniela", "Gabriel", "Julia"
    };
    const int count = (int)(sizeof(sample_names) / sizeof(sample_names[0]));

    for (int i = 0; i < count; i++) {
        fprintf(file, "%s\n", sample_names[i]);
    }

    fclose(file);
    printf("Arquivo de exemplo criado com %d nomes.\n\n", count);
}

/** Le os nomes de um arquivo (um por linha) para a matriz fornecida. @return quantidade lida. */
static int read_names(const char *path, char names[][MAX_NAME_LEN])
{
    FILE *file = fopen(path, "r");
    if (file == NULL) {
        fprintf(stderr, "Erro: nao foi possivel abrir '%s' para leitura.\n", path);
        exit(EXIT_FAILURE);
    }

    int count = 0;
    while (count < MAX_NAMES && fgets(names[count], MAX_NAME_LEN, file) != NULL) {
        strip_newline(names[count]);
        if (strlen(names[count]) > 0) {
            count++;
        }
    }

    fclose(file);
    return count;
}

/** Ordena os nomes lexicograficamente com Insertion Sort baseado em strcmp. */
static void sort_names(char names[][MAX_NAME_LEN], int count)
{
    char temp[MAX_NAME_LEN];

    for (int i = 1; i < count; i++) {
        strcpy(temp, names[i]);
        int j = i - 1;

        while (j >= 0 && strcmp(names[j], temp) > 0) {
            strcpy(names[j + 1], names[j]);
            j--;
        }
        strcpy(names[j + 1], temp);
    }
}

/** Grava a lista de nomes em um arquivo de saida, um por linha. */
static void write_names(const char *path, char names[][MAX_NAME_LEN], int count)
{
    FILE *file = fopen(path, "w");
    if (file == NULL) {
        fprintf(stderr, "Erro: nao foi possivel criar '%s' para escrita.\n", path);
        exit(EXIT_FAILURE);
    }

    for (int i = 0; i < count; i++) {
        fprintf(file, "%s\n", names[i]);
    }

    fclose(file);
}

static void print_names(char names[][MAX_NAME_LEN], int count)
{
    for (int i = 0; i < count; i++) {
        printf("  - %s\n", names[i]);
    }
}

int main(void)
{
    char names[MAX_NAMES][MAX_NAME_LEN];

    printf("=== Ordenacao de Nomes em Arquivo .txt ===\n\n");

    ensure_sample_file_exists(INPUT_FILE);

    int count = read_names(INPUT_FILE, names);
    printf("Nomes lidos de '%s' (%d no total):\n", INPUT_FILE, count);
    print_names(names, count);

    sort_names(names, count);
    write_names(OUTPUT_FILE, names, count);

    printf("\nNomes ordenados gravados em '%s':\n", OUTPUT_FILE);
    print_names(names, count);

    return 0;
}