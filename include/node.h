#ifndef NODE_H
#define NODE_H

#include <stdint.h>
#include <stdlib.h>
#include <stddef.h>
#include <stdio.h>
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

#define PORT 50000
#define MAX_PAYLOAD_SIZE 1200

typedef struct{
    int sockfd;
    struct sockaddr_in local_addr;
    struct sockaddr_in remote_addr;
    uint32_t sequence_number;
    atomic_bool running;
    Message_queue message_queue;

    pthread_t sender_thread;
    pthread_t reciever_thread;


    uint8_t sender_online;
    uint8_t reciever_online;
}Node;


int node_init(Node *node);

ssize_t node_send(Node *node, const uint8_t *message, size_t message_length);

ssize_t node_recieve(Node *node);

int node_shutdown(Node *node);

void *sender_work(void *args);

void *reciever_work(void *args);









#endif
