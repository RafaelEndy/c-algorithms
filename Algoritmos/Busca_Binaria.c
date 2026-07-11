/**
 * Busca Binaria - localiza um elemento em um vetor ORDENADO descartando
 * repetidamente a metade que nao pode conter o valor procurado.
 * Complexidade: O(log n), contra O(n) da busca linear.
 */

#include <stdio.h>

#define NOT_FOUND (-1)

/** Versao iterativa da busca binaria. @return indice do valor ou NOT_FOUND. */
static int binary_search_iterative(const int arr[], int size, int target)
{
    int low  = 0;
    int high = size - 1;

    while (low <= high) {
        int mid = low + (high - low) / 2; /* evita overflow de (low + high) */

        if (arr[mid] == target) {
            return mid;
        } else if (arr[mid] < target) {
            low = mid + 1;
        } else {
            high = mid - 1;
        }
    }

    return NOT_FOUND;
}

/** Versao recursiva da busca binaria. @return indice do valor ou NOT_FOUND. */
static int binary_search_recursive(const int arr[], int low, int high, int target)
{
    if (low > high) {
        return NOT_FOUND;
    }

    int mid = low + (high - low) / 2;

    if (arr[mid] == target) {
        return mid;
    } else if (arr[mid] < target) {
        return binary_search_recursive(arr, mid + 1, high, target);
    } else {
        return binary_search_recursive(arr, low, mid - 1, target);
    }
}

static void print_array(const int arr[], int size)
{
    printf("[ ");
    for (int i = 0; i < size; i++) {
        printf("%d ", arr[i]);
    }
    printf("]\n");
}

int main(void)
{
    const int arr[] = {2, 5, 8, 12, 16, 23, 38, 45, 56, 72, 91};
    const int size  = (int)(sizeof(arr) / sizeof(arr[0]));

    printf("=== Busca Binaria ===\n\n");
    printf("Vetor ordenado: ");
    print_array(arr, size);

    int target = 23;
    int result = binary_search_iterative(arr, size, target);
    printf("\n[Iterativa] Buscando %d -> %s",
           target, result != NOT_FOUND ? "encontrado no indice " : "nao encontrado\n");
    if (result != NOT_FOUND) {
        printf("%d\n", result);
    }

    int target2 = 100;
    int result2 = binary_search_recursive(arr, 0, size - 1, target2);
    printf("[Recursiva] Buscando %d -> %s",
           target2, result2 != NOT_FOUND ? "encontrado no indice " : "nao encontrado\n");
    if (result2 != NOT_FOUND) {
        printf("%d\n", result2);
    }

    return 0;
}