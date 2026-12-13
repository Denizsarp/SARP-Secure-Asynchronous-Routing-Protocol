#include <stdio.h>
#include "UI/opening.h"
#include "UI/globe.h"
#include "UI/ui.h"
#include <unistd.h>
#include <pthread.h>


int main(void){
    pthread_t op_thread;
    
    if(pthread_create(&op_thread, NULL, opening_work, NULL) != 0){
       printf("Error during opening creation!\n");
       return 1; 
    }

    pthread_join(op_thread, NULL);

    Node node;
    int node_init_t;
    //node initializing.
    if((node_init_t = node_init(&node)) != 0){
        printf("Node creation error!\n");
        return 1;
    }
    //node is now ready.
    
    pthread_t globe_thread;
    pthread_t sender_thread;
    pthread_t receiver_thread;

    pthread_t *globe_thread_ptr = &globe_thread;
    pthread_t *sender_thread_ptr = &sender_thread;
    pthread_t *receiver_thread_ptr = &receiver_thread;

    if(pthread_create(globe_thread_ptr, NULL, globe_work, &node) != 0){
        printf("Error during globe thread creation!\n");
        return 1;
    }

    if(pthread_create(sender_thread_ptr, NULL, sender_work, &node) != 0){
        printf("Error during sender thread creation!\n");
        return 1;
    }

    if(pthread_create(receiver_thread_ptr, NULL, reciever_work, &node) != 0){
        printf("Error during receiver thread creation!\n");
        return 1;
    }


    pthread_join(receiver_thread, NULL);
    pthread_join(sender_thread, NULL);
    pthread_join(globe_thread, NULL);

    printf("Closing...\n");

    return 0;
}