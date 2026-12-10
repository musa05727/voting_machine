/***********
 * Filename:machine.c 
 * Date:12/10/26 
 * Author: Musa Abdul Hamid 
 ************/

#include <fcntl.h>
#include <stdio.h>
#include <string.h>
#include <mqueue.h>
#include <unistd.h>
#include <stdlib.h>
#include <time.h>
#include <errno.h>
#include "helper.h"

int main(){
    Voters voters[15] = {0};
    mqd_t mq;
    int candidates[3] = {0};
    char buffer[1024];

    struct mq_attr attr = {0};
    attr.mq_maxmsg = 10;
    attr.mq_msgsize = 1024;

    mq = mq_open("/votemachine", O_RDONLY | O_CREAT, 0666, &attr);

    if(mq == -1){
        perror("mq_open");
        exit(1);
    }

    // Set voting time limit
    struct timespec deadline;

    if(clock_gettime(CLOCK_REALTIME, &deadline) == -1){
        perror("clock_gettime");
        mq_close(mq);
        mq_unlink("/votemachine");
        exit(1);
    }

    deadline.tv_sec += 60;

    printf("Voting machine started!\n");
    printf("You have 60 seconds to vote!\n");

    for(int i = 0; i < 15; i++){

        struct timespec now;
        if(clock_gettime(CLOCK_REALTIME, &now) == -1){
            perror("clock_gettime");
            mq_close(mq);
            mq_unlink("/votemachine");
            exit(1);
        }

        if(now.tv_sec >= deadline.tv_sec){
            printf("Voting time expired!\n");
            break;
        }

        if(mq_timedreceive(mq, buffer, sizeof(buffer),
                           NULL, &deadline) == -1){

            if(errno == ETIMEDOUT){
                printf("Voting time expired!\n");
                break;
            }

            perror("mq_timedreceive");
            mq_close(mq);
            mq_unlink("/votemachine");
            exit(1);
        }

        memcpy(&voters[i], buffer, sizeof(Voters));

        int duplicate = 0;

        for(int j = 0; j < i; j++){
            if(strcmp(voters[i].username, voters[j].username) == 0){
                duplicate = 1;
                break;
            }
        }

        printf("Voter username: %s\n", voters[i].username);

        if(duplicate == 1){
            printf("Duplicate username! Vote rejected.\n");
            i--;

        }else if(voters[i].vote == 'A' || voters[i].vote == 'a'){
            candidates[0]++;
            printf("Voter's candidate choice: John Smith\n");

        }else if(voters[i].vote == 'B' || voters[i].vote == 'b'){
            candidates[1]++;
            printf("Voter's candidate choice: George Adam\n");

        }else if(voters[i].vote == 'C' || voters[i].vote == 'c'){
            candidates[2]++;
            printf("Voter's candidate choice: Thomas Muller\n");

        }else{
            printf("Invalid vote\n");
            i--;
        }

        printf("Votes received: %d/15\n\n", i + 1);
    }

    int total = candidates[0] + candidates[1] + candidates[2];

    printf("\nVoting has ended!\n");
    printf("Total votes received: %d/15\n", total);

    if(total == 0){
        printf("No votes were received.\n");
    }else{
        win_decider(0, candidates);
    }

    mq_close(mq);
    mq_unlink("/votemachine");

    
    return 0;
}