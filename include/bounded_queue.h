#ifndef BOUNDED_QUEUE_H
#define BOUNDED_QUEUE_H

#include <pthread.h>

#define BQ_CAPACITY 10    //Max queue size

//Thread-safe transfer queue
struct bounded_queue{
    int buffer[BQ_CAPACITY];   //transfer IDs
    int head;                  //next pop
    int tail;                  //next push
    int count;                 //items in queue
    pthread_mutex_t lock;      //one thread at a time
    pthread_cond_t not_full;    //producers wait
    pthread_cond_t not_empty;   //consumers wait
};

void bq_init(struct bounded_queue *q);  //set up an empty queue
void bq_push(struct bounded_queue *q, int transfer_id); //add, wait if full
int bq_pop(struct bounded_queue *q);   //remove, wait if empty
void bq_destroy(struct bounded_queue *q);   //clean up

#endif