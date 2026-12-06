#ifndef QUEUE_H
#define QUEUE_H

#include <stdlib.h>
#include <stdbool.h>

struct Queue {
       int capacity;
          int curr;

   void ** entries;
};


bool isQueueEmpty(void * queuePtr){
    struct Queue * queue = queuePtr;
    return queue->curr <0;
}

void * createQueue(int capacity){
    struct Queue * queue = malloc(sizeof(struct Queue));

    queue->capacity = capacity;
    queue->entries = malloc(sizeof(void *) * capacity);
    queue->curr = 0;
    return queue;
}

void * pop(void * queuePtr){
    struct Queue * queue = queuePtr;
    if (queue->curr < 0)
    {
        // not initialized
        exit(EXIT_FAILURE);
        return NULL;
    }
    void * el = queue->entries[--queue->curr];

    if (el == NULL)
        exit(EXIT_FAILURE);

    return el;
}


void push(void * queuePtr, void * entry){
    struct Queue * queue = queuePtr;

    if (entry == NULL)
        exit(EXIT_FAILURE);

    if (queue->curr == queue->capacity)
        exit(EXIT_FAILURE);
    queue->entries[queue->curr++] = entry;
}

void freeQueue(void * ptr){
     struct Queue * queue = ptr;
     free(queue->entries);
     free(queue);
}


#endif