/**
 *@file queue.c
 *
 *@brief Implementation of the queue and its functionalities.
 *
 *This file contains the implementations of the functions used to create and interact with a queue.
 *
 *The available functions are:
 * - createQueue
 * - enqueue
 * - dequeue
 * - empty
 * - freeQueue
 *
 *@see queue.h
 *
 *@authors
 *Davide Giaccherini, Francesco Gaia
 */
#include <stdbool.h>
#include <stdlib.h>
#include "../include/queue.h"

/**
 *@struct node
 *@brief Struct used to store the information in the queue.
 *
 *@note This struct should not be used directly by the user.
 */
typedef struct node{
    void* node; ///< Pointer to generic data.
    struct node* next; ///< Pointer to the next element.
}*List;

/**
 *@struct Queue
 *@brief Struct used to represent a queue.
 *
 *@note This struct should not be used directly by the user.
 */
struct queue{
    List first; ///< Pointer to the first element of the queue. NULL if the queue is empty.
    List last; ///< Pointer to the last element of the queue. NULL if the queue is empty.
    int n_elem; ///< Number of elements in the queue. Starts at 0.
};

/**
 *@brief Allocates, initializes, and returns a queue.
 *
 *@return The allocated queue, or NULL if an error occurs.
 */
Queue createQueue(){
    Queue q = malloc(sizeof(struct queue));
    if(q){
        q->first = NULL;
        q->last = NULL;
        q->n_elem = 0;
    }
    return q;
}

/**
 *@brief Enqueues an element into an existing queue.
 *
 *@param queue An existing queue.
 *@param node A pointer to generic data.
 *@return 1 if the operation is successful, 0 otherwise.
 */
int enqueue(Queue queue, void* node){
    int ret = 0;
    if(queue && node){
        List elem = malloc(sizeof(node));
        if(elem){
            elem->node = node;
            elem->next = NULL;
            if(!queue->first){
                queue->first = elem;
                queue->last = elem;
            }else{
                queue->last->next = elem;
                queue->last = elem;
            }
            queue->n_elem++;
            ret = 1;
        }
    }
    return ret;
}

/**
 *@brief Dequeues and returns an element.
 *
 *Removes and returns the next element in the queue.
 *
 *@param queue A pointer to an existing queue.
 *@return A pointer to the dequeued element.
 */
void* dequeue(Queue queue){
    void* node = NULL;
    if(queue){
        if(queue->first){
            List elem = queue->first;
            node = elem->node;
            queue->first = elem->next;
            free(elem);
            queue->n_elem--;
            if(queue->n_elem == 0)
                queue->last = NULL;
        }
    }
    return node;
}

/**
 *@brief Checks if the queue is empty.
 *
 *@param queue A pointer to an existing queue.
 *@return true if the queue is empty, false otherwise.
 */
bool empty(Queue queue){
    bool ret = false;
    if(queue){
        if(queue->n_elem == 0)
            ret = true;
    }
    return ret;
}

/**
 *@brief Frees the queue completely.
 *
 *@note The elements stored in the queue are not freed; only the `List` structure is deallocated.
 */
void freeQueue(Queue queue){
    if(queue){
        if(!empty(queue)){
            List elem = queue->first;
            List next;
            while(elem){
                next = elem->next;
                free(elem);
                elem = next;
            }
        }
        free(queue);
    }
}
