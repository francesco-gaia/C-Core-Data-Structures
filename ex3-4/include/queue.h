/**
 *@file queue.h
 *
 *@brief Header file for a simple queue implementation.
 *
 *This file contains the functions necessary to create and manage a queue.
 *The queue can store generic data.
 *The user should not interact with the queue directly but should use the provided functions.
 *
 *@note The queue uses a linked list to store elements.
 *
 *@see queue.c
 *
 *@authors
 *Davide Giaccherini, Francesco Gaia
 */
#ifndef queue_h
#define queue_h
#include <stdbool.h>

/**
 *@struct Queue
 *@brief Struct used to represent a queue.
 */
typedef struct queue *Queue;

/**
 *@brief Allocates, initializes, and returns a queue.
 *
 *@return The allocated queue, or NULL if an error occurs.
 */
Queue createQueue();

/**
 *@brief Enqueues an element into an existing queue.
 *
 *@param queue An existing queue.
 *@param node A pointer to generic data.
 *@return 1 if the operation is successful, 0 otherwise.
 */
int enqueue(Queue queue, void* node);

/**
 *@brief Dequeues and returns an element.
 *
 *Removes and returns the next element in the queue.
 *
 *@param queue A pointer to an existing queue.
 *@return A pointer to the dequeued element.
 */
void* dequeue(Queue queue);

/**
 *@brief Checks if the queue is empty.
 *
 *@param queue A pointer to an existing queue.
 *@return true if the queue is empty, false otherwise.
 */
bool empty(Queue queue);

/**
 *@brief Frees the queue completely.
 *
 *@note The elements stored in the queue are not freed; only the container is deallocated.
 */
void freeQueue(Queue queue);
#endif
