#include <stdio.h>
#include "UI/opening.h"
#include "UI/globe.h"
#include <unistd.h>


int main(void){
    opening();
    sleep(1);
    fflush(stdout);
    printf("\n");

    globe_animation();
    return 0;
}