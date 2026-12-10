#include <fcntl.h>
#include <stdio.h> 
#include <string.h> 
#include <mqueue.h> 
#include <unistd.h>
#include <stdlib.h>
#include "helper.h"
typedef struct
{
    char usernames[15][30]; 
    char vote;
}Voters;

int main(){
    Voters voters[15] = {0}; 
    mqd_t mq; 
    int candidates[3] = {0}; 
    char buffer[1024]; 
    

    mq = mq_open("/votemachine", O_RDONLY);
    if(mq == -1){
        perror("mq_open"); 
        exit(1); 
    }
    sleep(1); 

    for(int i = 0; i<15; i++){
        if(mq_receive(mq, buffer, sizeof(buffer), NULL) == - 1){
            perror("mq_receive"); 
            exit(1); 
        }

        strcpy(voters[i].usernames[i], buffer); 

        printf("Voter username: %s", voters[i].usernames[i]); 

        if(mq_receive(mq, buffer, sizeof(buffer), NULL) == - 1){
            perror("mq_receive"); 
            exit(1); 
        }
        if(buffer[0] == 'A' || buffer[0] == 'a' || buffer[0] == 'B' || buffer[0] == 'b' || 
            buffer[0] == 'C' || buffer[0] == 'c' ){
                 voters[i].vote = buffer[0]; 
            }else{
                printf("Invalid vote\n"); 
            }

        if(voters[i].vote == 'A' || voters[i].vote == 'a'){
            candidates[0]++;
            printf("Voter's candidate choice: Candidate %c\n", 'A'); 
        }else if(voters[i].vote == 'B' || voters[i].vote == 'b'){
            candidates[1]++; 
            printf("Voter's candidate choice: Candidate %c\n", 'B'); 
        }else if(voters[i].vote == 'C' || voters[i].vote == 'c'){
            candidates[2]++; 
            printf("Voter's candidate choice: Candidate %c\n", 'C'); 
        }

        

    }
    int biggest_index = 0; 
    win_decider(biggest_index, candidates); 
    if(mq_close(mq) == -1 ){
        perror("mq_close");
        exit(1); 
    }
    if(mq_unlink("/votemachine" ) == -1){
        perror("mq_unlink"); 
        exit(1); 
    }

    return 0; 
}