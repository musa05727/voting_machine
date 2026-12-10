/*******
 * Filename: voter.c
 * Author: Musa Abdul Hamid 
 * Date: 12/10/26 
 *******/


#include <fcntl.h>
#include <stdio.h>
#include <string.h>
#include <mqueue.h>
#include <stdlib.h>
#include "helper.h"

int main(){
    mqd_t mq;
    Voters voter = {0};

    
    mq = mq_open("/votemachine", O_WRONLY);

    if(mq == -1){
        perror("mq_open");
        exit(1);
    }

    for(int i = 0; i < 15; i++){
        printf("Enter username: ");

        if(scanf("%29s", voter.username) != 1){
            break;
        }
        //all candidates
        printf("Candidates (type A, B, or C):\n");
        printf("Candidate A (John Smith)\n");
        printf("Candidate B (George Adam)\n");
        printf("Candidate C (Thomas Muller)\n");

        if(scanf(" %c", &voter.vote) != 1){
            break;
        }

        if(mq_send(mq, (char *)&voter, sizeof(voter), 0) == -1){
            perror("mq_send");
            mq_close(mq);
            exit(1);
        }

    }

    if(mq_close(mq) == -1){
        perror("mq_close");
        exit(1);
    }

    return 0;
}