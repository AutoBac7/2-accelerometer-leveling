#ifndef QNODES_H
#define QNODES_H

/*         //                                                                                             \\
          //                                                                                               \\
         //  This is the header file for the Queue, this allows other files to call the functions           \\
        //                                      contained within                                             \\
        \\                                                                                                   //
         \\                                                                                                 //
          \\                                                                                               //           */


		  				// creates the structure of the queue's Nodes
typedef struct QueueNode {
	int value;					 // holds the Node
	struct QueueNode *next;		//  points the the next Node
} QueueNode;

typedef struct {				// the structure of the Queue
	QueueNode *front;
	QueueNode *rear;
	unsigned int length;
} Queue;


// these all need to be accessed anywhere
void queue_init(Queue *queue);

int queue_is_empty(const Queue *queue);

int queue_is_full(const Queue *queue);

int queue_enqueue(Queue *queue, int value);

int queue_dequeue(Queue *queue, int *value);

void queue_clear(Queue *queue);


#endif /* QNODES_H */
