/**
 * Merge Sort - "dividir para conquistar": divide o vetor recursivamente
 * ate sub-vetores de tamanho 1 e os mescla (merge) de volta em ordem.
 * Complexidade: O(n log n) em todos os casos, custo de memoria O(n).
 */

#include <stdio.h>
#include <stdlib.h>

static void print_array(const int arr[], int size)
{
    printf("[ ");
    for (int i = 0; i < size; i++) {
        printf("%d ", arr[i]);
    }
    printf("]\n");
}

/** Mescla dois sub-vetores ja ordenados: arr[low..mid] e arr[mid+1..high]. */
static void merge(int arr[], int low, int mid, int high)
{
    int left_size  = mid - low + 1;
    int right_size = high - mid;

    int *left  = malloc(left_size  * sizeof(int));
    int *right = malloc(right_size * sizeof(int));
    if (left == NULL || right == NULL) {
        fprintf(stderr, "Erro: falha ao alocar memoria.\n");
        exit(EXIT_FAILURE);
    }

    for (int i = 0; i < left_size; i++)  left[i]  = arr[low + i];
    for (int j = 0; j < right_size; j++) right[j] = arr[mid + 1 + j];

    int i = 0, j = 0, k = low;

    while (i < left_size && j < right_size) {
        arr[k++] = (left[i] <= right[j]) ? left[i++] : right[j++];
    }
    while (i < left_size)  arr[k++] = left[i++];
    while (j < right_size) arr[k++] = right[j++];

    free(left);
    free(right);
}

/** Ordena arr[low..high] em ordem crescente usando Merge Sort. */
static void merge_sort(int arr[], int low, int high)
{
    if (low < high) {
        int mid = low + (high - low) / 2;
        merge_sort(arr, low, mid);
        merge_sort(arr, mid + 1, high);
        merge(arr, low, mid, high);
    }
}

int main(void)
{
    int arr[] = {38, 27, 43, 3, 9, 82, 10, 55, 1};
    const int size = (int)(sizeof(arr) / sizeof(arr[0]));

    printf("=== Merge Sort ===\n\n");

    printf("Antes:  ");
    print_array(arr, size);

    merge_sort(arr, 0, size - 1);

    printf("Depois: ");
    print_array(arr, size);

    return 0;
}