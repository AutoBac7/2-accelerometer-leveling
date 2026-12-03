/*         //                                                           \\
          //                                                             \\
         //        This is the implementation of linked lists             \\
        //                   in the form of queues                         \\
        \\                  this was done manually                         //
         \\                                                               //
          \\                                                             //           */



#include <stdlib.h>
#include "qNodes.h"
#define QUEUE_MAX_LENGTH 10
								//starting of the queue, sets the queue to empty
void queue_init(Queue *queue)
{
	if (queue == NULL) {
		return;
	}
	queue->front = NULL;
	queue->rear = NULL;
	queue->length = 0;
}

										// checks if the queue is empty, helps avoid null value issues
int queue_is_empty(const Queue *queue)
{
	return queue == NULL || queue->length == 0;
}

										// same but if the queue is full
int queue_is_full(const Queue *queue)
{
	return queue != NULL && queue->length >= QUEUE_MAX_LENGTH;
}

						 // Returns 1 on success; returns 0 if full or allocation fails.
						//  Queues are FIFO as such are perfect for handling this type of data managment
					   //   this is used to add values to the queue
int queue_enqueue(Queue *queue, int value)		
{
	QueueNode *node;

	if (queue == NULL || queue_is_full(queue)) {
		return 0;
	}

	node = malloc(sizeof(*node));
	if (node == NULL) {
		return 0;
	}

	node->value = value;
	node->next = NULL;
	if (queue->rear == NULL) {
		queue->front = node;
	} else {
		queue->rear->next = node;
	}
	queue->rear = node;
	queue->length++;
	return 1;
}

						 // Returns 1 on success; returns 0 if empty or value is NULL.
						//  Takes the oldest value from the queue, or pops the oldest value
int queue_dequeue(Queue *queue, int *value)
{
	QueueNode *node;

	if (queue == NULL || value == NULL || queue->front == NULL) {
		return 0;
	}

	node = queue->front;
	*value = node->value;
	queue->front = node->next;
	if (queue->front == NULL) {
		queue->rear = NULL;
	}
	free(node);
	queue->length--;
	return 1;
}
								// clears the queue
void queue_clear(Queue *queue)
{
	int value;

	if (queue == NULL) {
		return;
	}
	while (queue_dequeue(queue, &value)) {
		/* queue_dequeue frees each node. */
	}
}
