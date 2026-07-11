/**
 * Selection Sort - a cada passagem, encontra o menor elemento do
 * restante do vetor e o troca de posicao com o primeiro nao ordenado.
 * Complexidade: O(n^2) em todos os casos, poucas trocas (O(n) no total).
 */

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
 * Ordena o vetor em ordem crescente usando Selection Sort.
 *
 * Diferente do Bubble Sort, aqui as trocas so acontecem uma vez por
 * passagem (no final, apos encontrar o menor elemento restante), o que
 * torna o Selection Sort vantajoso quando o custo de escrita/troca e alto.
 */
static void selection_sort(int arr[], int size)
{
    for (int i = 0; i < size - 1; i++) {
        int min_index = i;

        for (int j = i + 1; j < size; j++) {
            if (arr[j] < arr[min_index]) {
                min_index = j;
            }
        }

        if (min_index != i) {
            swap(&arr[i], &arr[min_index]);
        }
    }
}

int main(void)
{
    int arr[] = {64, 25, 12, 22, 11, 90, 34};
    const int size = (int)(sizeof(arr) / sizeof(arr[0]));

    printf("=== Selection Sort ===\n\n");

    printf("Antes:  ");
    print_array(arr, size);

    selection_sort(arr, size);

    printf("Depois: ");
    print_array(arr, size);

    return 0;
}