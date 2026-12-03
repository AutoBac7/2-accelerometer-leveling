#ifndef QNODES_H
#define QNODES_H

typedef struct QueueNode {
	int value;
	struct QueueNode *next;
} QueueNode;

typedef struct {
	QueueNode *front;
	QueueNode *rear;
	unsigned int length;
} Queue;

void queue_init(Queue *queue);

int queue_is_empty(const Queue *queue);

int queue_is_full(const Queue *queue);

int queue_enqueue(Queue *queue, int value);

int queue_dequeue(Queue *queue, int *value);

void queue_clear(Queue *queue);


#endif /* QNODES_H */
