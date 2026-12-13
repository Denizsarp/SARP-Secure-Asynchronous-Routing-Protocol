#include <stdio.h>
#include<unistd.h>
#include <pthread.h>
#include "ui.h"

#define GREEN "\033[1;32m"
#define RESET "\033[0m"



void opening(void){


    printf(GREEN
            "   _____     ___      ____      ____ \n"
            "  / ___/    /   |    / __ \\    / __ \\\n"
            "  \\__ \\    / /| |   / /_/ /   / /_/ /\n"
            " ___/ /   / ___ |  / _, _/   / ____/ \n"
            "/____/   /_/  |_| /_/ |_|   /_/      \n"
            RESET);

    printf("\n");
    printf("\n");
    printf(GREEN"SECURE-ASYNCHRONOUS-ROUTING-PROTOCOL CLIENT\n"RESET);
    printf(GREEN"version 2.0"RESET);
    printf("\n");
    printf(GREEN"all rights reserved..."RESET);
    printf("\n");
    printf("\n");
    printf(GREEN"Loading...%%7 \n"RESET);
    sleep(2);
    printf(GREEN"Loading...%%23 \n"RESET);
    sleep(1);
    printf(GREEN"Loading...%%45 \n"RESET);
    sleep(3);
    printf(GREEN"Loading...%%70 \n"RESET);
    sleep(1);
    printf(GREEN"Loading...%%100 \n"RESET);
    printf("\n");
    
    fflush(stdout);

    return;

}


//wrapper function for opening()
void opening_work(void *arg){

    pthread_mutex_lock(&ui_mutex);

    opening();

    pthread_mutex_unlock(&ui_mutex);

    return NULL;
}