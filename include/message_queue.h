#ifndef MESSAGE_QUEUE_H
#define MESSAGE_QUEUE_H
#include <stdint.h>
#include <pthread.h>

#define DEVICE_ID_SIZE 8
#define MAX_MESSAGE_LENGTH 1200
#define MAX_QUEUE_SIZE 16



typedef struct{
    uint8_t event_type;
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


int message_queue_push(Message_queue *queue, Event *event);

int message_queue_pop(Message_queue *queue, Event *event);


#endif