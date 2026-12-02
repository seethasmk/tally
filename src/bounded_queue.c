#include "bounded_queue.h"

//set up an empty queue with locks and wait rooms
void bq_init(struct bounded_queue *q){
    q->head = 0;
    q->tail = 0;
    q->count = 0;
    pthread_mutex_init(&q->lock, NULL);
    pthread_cond_init(&q->not_full, NULL);
    pthread_cond_init(&q->not_empty, NULL);
}

//add transfer to the queue; sleep if full, then wake a consumer
void bq_push(struct bounded_queue *q, int transfer_id){
    pthread_mutex_lock(&q->lock);
    while (q->count == BQ_CAPACITY)
    {
        pthread_cond_wait(&q->not_full, &q->lock);
    }
    q->buffer[q->tail] = transfer_id;
    q->tail = (q->tail+1)%BQ_CAPACITY;
    q->count++;
    pthread_cond_signal(&q->not_empty);
    pthread_mutex_unlock(&q->lock);
}

//remove a transfer from the queue; sleep if empty, then wake a producer
int bq_pop(struct bounded_queue *q){
    pthread_mutex_lock(&q->lock);
    while(q->count == 0)
    {
        pthread_cond_wait(&q->not_empty, &q->lock);
    }
    int transfer_id = q->buffer[q->head];
    q->head = (q->head+1)%BQ_CAPACITY;
    q->count--;
    pthread_cond_signal(&q->not_full);
    pthread_mutex_unlock(&q->lock);
    return transfer_id;
}

//clean up the lock and wait rooms
void bq_destroy(struct bounded_queue *q){
    pthread_mutex_destroy(&q->lock);
    pthread_cond_destroy(&q->not_full);
    pthread_cond_destroy(&q->not_empty);
}