// 01-12-2026
//MESSAGE SEMAPHORE QUEUE DEFINING 
//Deniz Sarp Yazicioglu



#include <stdio.h>
#include <stdint.h>
#include <time.h>
#include <pthread.h>

#define DEVICE_ID_SIZE 8
#define MAX_MESSAGE_LENGTH 1200
#define MAX_QUEUE_SIZE 16



typedef struct{
    uint8_t event_type; //0 -> log---  1 -> recieved--- 2-> sent.
    time_t message_time;
    uint8_t sender_id[DEVICE_ID_SIZE];
    char message[MAX_MESSAGE_LENGTH];
}Event;

typedef struct{
    Event event_queue[16];

    size_t head;
    size_t tail;
    size_t count;

    pthread_mutex_t mutex_lock;
}Message_queue;


int message_queue_push(Message_queue *queue, Event *event){
    if(event == NULL){
        return -1;
    }

    pthread_mutex_lock(&queue->mutex_lock);

    queue->event_queue[queue->tail] = *event;
    queue->count++;
    queue->tail = (queue->tail + 1) % 16;

    pthread_mutex_unlock(&queue->mutex_lock);

    return 0;
}

int message_queue_pop(Message_queue *queue, Event *event){
    if(queue->count == 0 || queue == NULL){
        return -1;
    }

    pthread_mutex_lock(&queue->mutex_lock);

    *event = queue->event_queue[queue->head];
    queue->head = (queue->head + 1) % 16;
    queue->count--;

    pthread_mutex_unlock(&queue->mutex_lock);

    return 0;
}



