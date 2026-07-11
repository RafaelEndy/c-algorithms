/**
 * Fila (Queue) FIFO - First In, First Out, implementada com vetor circular.
 * Complexidade: enqueue O(1), dequeue O(1).
 */

#include <stdbool.h>
#include <stdio.h>

#define QUEUE_CAPACITY 5

typedef struct {
    int  data[QUEUE_CAPACITY];
    int  front;
    int  rear;
    int  size;
} Queue;

/** Inicializa a fila em um estado vazio valido. */
static void queue_init(Queue *queue)
{
    queue->front = 0;
    queue->rear  = -1;
    queue->size  = 0;
}

static bool queue_is_empty(const Queue *queue)
{
    return queue->size == 0;
}

static bool queue_is_full(const Queue *queue)
{
    return queue->size == QUEUE_CAPACITY;
}

/**
 * Insere um elemento no final da fila.
 * @return true em caso de sucesso, false se a fila estiver cheia.
 */
static bool queue_enqueue(Queue *queue, int value)
{
    if (queue_is_full(queue)) {
        return false;
    }

    queue->rear = (queue->rear + 1) % QUEUE_CAPACITY;
    queue->data[queue->rear] = value;
    queue->size++;
    return true;
}

/**
 * Remove o elemento na frente da fila.
 * @param out_value  Ponteiro onde o valor removido sera armazenado.
 * @return true em caso de sucesso, false se a fila estiver vazia.
 */
static bool queue_dequeue(Queue *queue, int *out_value)
{
    if (queue_is_empty(queue)) {
        return false;
    }

    *out_value = queue->data[queue->front];
    queue->front = (queue->front + 1) % QUEUE_CAPACITY;
    queue->size--;
    return true;
}

static void queue_print(const Queue *queue)
{
    printf("Fila: [ ");
    int index = queue->front;
    for (int i = 0; i < queue->size; i++) {
        printf("%d ", queue->data[index]);
        index = (index + 1) % QUEUE_CAPACITY;
    }
    printf("]\n");
}

int main(void)
{
    Queue queue;
    queue_init(&queue);

    printf("=== Fila FIFO ===\n\n");

    queue_enqueue(&queue, 10);
    queue_enqueue(&queue, 20);
    queue_enqueue(&queue, 30);
    queue_print(&queue);

    int removed;
    if (queue_dequeue(&queue, &removed)) {
        printf("Removido: %d\n", removed);
    }
    queue_print(&queue);

    queue_enqueue(&queue, 40);
    queue_enqueue(&queue, 50);
    queue_print(&queue);

    return 0;
}