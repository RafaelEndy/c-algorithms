/**
 * Fila Circular - reaproveita espacos liberados no vetor usando o
 * operador modulo (%), evitando o desperdicio de memoria de uma fila comum.
 * Complexidade: insercao O(1), remocao O(1).
 */

#include <stdbool.h>
#include <stdio.h>

#define QUEUE_CAPACITY 5

typedef struct {
    int data[QUEUE_CAPACITY];
    int front;
    int rear;
    int size;
} CircularQueue;

static void cqueue_init(CircularQueue *queue)
{
    queue->front = 0;
    queue->rear  = -1;
    queue->size  = 0;
}

static bool cqueue_is_empty(const CircularQueue *queue)
{
    return queue->size == 0;
}

static bool cqueue_is_full(const CircularQueue *queue)
{
    return queue->size == QUEUE_CAPACITY;
}

/**
 * Insere um elemento reaproveitando espacos liberados no vetor.
 * @return true em caso de sucesso, false se a fila estiver cheia.
 */
static bool cqueue_enqueue(CircularQueue *queue, int value)
{
    if (cqueue_is_full(queue)) {
        return false;
    }

    queue->rear = (queue->rear + 1) % QUEUE_CAPACITY;
    queue->data[queue->rear] = value;
    queue->size++;
    return true;
}

/**
 * Remove o elemento na frente da fila.
 * @return true em caso de sucesso, false se a fila estiver vazia.
 */
static bool cqueue_dequeue(CircularQueue *queue, int *out_value)
{
    if (cqueue_is_empty(queue)) {
        return false;
    }

    *out_value = queue->data[queue->front];
    queue->front = (queue->front + 1) % QUEUE_CAPACITY;
    queue->size--;
    return true;
}

static void cqueue_print(const CircularQueue *queue)
{
    printf("Fila circular: [ ");
    int index = queue->front;
    for (int i = 0; i < queue->size; i++) {
        printf("%d ", queue->data[index]);
        index = (index + 1) % QUEUE_CAPACITY;
    }
    printf("]\n");
}

int main(void)
{
    CircularQueue queue;
    cqueue_init(&queue);

    printf("=== Fila Circular ===\n\n");

    cqueue_enqueue(&queue, 10);
    cqueue_enqueue(&queue, 20);
    cqueue_enqueue(&queue, 30);
    cqueue_enqueue(&queue, 40);
    cqueue_enqueue(&queue, 50);
    cqueue_print(&queue);

    int removed;
    cqueue_dequeue(&queue, &removed);
    printf("Removido: %d\n", removed);
    cqueue_dequeue(&queue, &removed);
    printf("Removido: %d\n", removed);
    cqueue_print(&queue);

    printf("\nReaproveitando espacos liberados:\n");
    cqueue_enqueue(&queue, 60);
    cqueue_enqueue(&queue, 70);
    cqueue_print(&queue);

    return 0;
}