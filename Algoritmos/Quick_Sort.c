/**
 * Quick Sort - "dividir para conquistar": escolhe um pivo, particiona o
 * vetor (esquema de Lomuto) e ordena as duas partes recursivamente.
 * Complexidade: O(n log n) em media, O(n^2) no pior caso.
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

/** Particiona arr[low..high] usando o ultimo elemento como pivo (esquema de Lomuto). */
static int partition(int arr[], int low, int high)
{
    int pivot = arr[high];
    int i = low - 1;

    for (int j = low; j < high; j++) {
        if (arr[j] < pivot) {
            i++;
            swap(&arr[i], &arr[j]);
        }
    }

    swap(&arr[i + 1], &arr[high]);
    return i + 1;
}

/** Ordena arr[low..high] em ordem crescente usando Quick Sort. */
static void quick_sort(int arr[], int low, int high)
{
    if (low < high) {
        int pivot_index = partition(arr, low, high);
        quick_sort(arr, low, pivot_index - 1);
        quick_sort(arr, pivot_index + 1, high);
    }
}

int main(void)
{
    int arr[] = {38, 27, 43, 3, 9, 82, 10, 55, 1};
    const int size = (int)(sizeof(arr) / sizeof(arr[0]));

    printf("=== Quick Sort ===\n\n");

    printf("Antes:  ");
    print_array(arr, size);

    quick_sort(arr, 0, size - 1);

    printf("Depois: ");
    print_array(arr, size);

    return 0;
}