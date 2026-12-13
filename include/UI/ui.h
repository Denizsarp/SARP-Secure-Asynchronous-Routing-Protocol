#ifndef UI_H
#define UI_H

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


extern pthread_mutex_t ui_mutex;

void log_display(Event *event);

void rec_message_display(Event *event);

void sent_message_display(Event *event);

void ui_run(Node *node);





#endif