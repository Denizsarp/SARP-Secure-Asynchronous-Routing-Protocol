#include <stdint.h>
#include <stdlib.h>
#include <stdio.h>
#include <stddef.h>
#include <unistd.h>
#include <string.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <netinet/in.h>
#include <pthread.h>
#include <stdatomic.h>
#include <poll.h>
#include "parser.h"
#include "packet.h"
#include "serializer.h"
#include "message_queue.h"
#include "node.h"


pthread_mutex_t ui_mutex = PTHREAD_MUTEX_INITIALIZER;

void log_display(Event *event){
    printf("%s ~ %s\n", event->message_time, event->message);
    return;
}

void rec_message_display(Event *event){
    printf("%s ~ %u: %s\n", event->message_time, event->sender_id, event->message);
    return;
}


void sent_message_display(Event *event){
    printf("%s You: %s\n", event->message_time, event->message);
    return;
}

void ui_run(Node *node){
    while(1){
        Event current_event;
        Event *event_ptr = &current_event;

        int fetch_message_t;

        if((fetch_message_t = message_queue_pop(&node->message_queue, event_ptr)) < 0){
            printf("Message display error!\n");
            return;
        }

        if(current_event.event_type == 0){
            log_display(event_ptr);
            continue;
        }
        if(current_event.event_type == 1){
            rec_message_display(event_ptr);
            continue;
        }
        if(current_event.event_type == 2){
            sent_message_display(event_ptr);
            continue;
        }
        if(current_event.event_type == 3){
            continue; //key switch packet arrived
        }
        else{
            printf("Unidentified log format arrived!\n");
            continue;
        }
    }
}

