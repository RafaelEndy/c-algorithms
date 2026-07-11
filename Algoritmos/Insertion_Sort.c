/**
 * Insertion Sort - constroi o vetor ordenado incrementalmente, inserindo
 * cada elemento na posicao correta entre os ja ordenados (como organizar
 * cartas de baralho na mao). Complexidade: O(n^2) pior caso, O(n) melhor caso.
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

/**
 * Ordena o vetor em ordem crescente usando Insertion Sort.
 *
 * Para cada elemento a partir do indice 1, desloca os elementos maiores
 * que ele uma posicao a frente ate encontrar o local correto de insercao.
 */
static void insertion_sort(int arr[], int size)
{
    for (int i = 1; i < size; i++) {
        int key = arr[i];
        int j = i - 1;

        while (j >= 0 && arr[j] > key) {
            arr[j + 1] = arr[j];
            j--;
        }

        arr[j + 1] = key;
    }
}

int main(void)
{
    int arr[] = {64, 34, 25, 12, 22, 11, 90};
    const int size = (int)(sizeof(arr) / sizeof(arr[0]));

    printf("=== Insertion Sort ===\n\n");

    printf("Antes:  ");
    print_array(arr, size);

    insertion_sort(arr, size);

    printf("Depois: ");
    print_array(arr, size);

    return 0;
}