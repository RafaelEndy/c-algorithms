/**
 * Bubble Sort - compara pares adjacentes e os troca quando fora de ordem,
 * fazendo os maiores valores "flutuarem" ate o final a cada passagem.
 * Complexidade: O(n^2) pior/medio caso, O(n) melhor caso (com early exit).
 */

#include <stdbool.h>
#include <stdio.h>

static void print_array(const int arr[], int size)
{
    printf("[ ");
    for (int i = 0; i < size; i++) {
        printf("%d ", arr[i]);
    }
    printf("]\n");
}

static void swap(int *a, int *b)
{
    int temp = *a;
    *a = *b;
    *b = temp;
}

/**
 * Ordena o vetor em ordem crescente usando Bubble Sort.
 *
 * Otimizacao: se uma passagem completa nao realizar nenhuma troca,
 * o vetor ja esta ordenado e o algoritmo encerra antecipadamente.
 */
static void bubble_sort(int arr[], int size)
{
    for (int i = 0; i < size - 1; i++) {
        bool swapped = false;

        for (int j = 0; j < size - i - 1; j++) {
            if (arr[j] > arr[j + 1]) {
                swap(&arr[j], &arr[j + 1]);
                swapped = true;
            }
        }

        if (!swapped) {
            break;
        }
    }
}

int main(void)
{
    int arr[] = {64, 34, 25, 12, 22, 11, 90};
    const int size = (int)(sizeof(arr) / sizeof(arr[0]));

    printf("=== Bubble Sort ===\n\n");

    printf("Antes:  ");
    print_array(arr, size);

    bubble_sort(arr, size);

    printf("Depois: ");
    print_array(arr, size);

    return 0;
}