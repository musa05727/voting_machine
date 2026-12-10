#include <fcntl.h>
#include <stdio.h> 
#include <string.h> 
#include <mqueue.h> 
#include <stdlib.h>
 
int main(){
    mqd_t mq; 
    struct mq_attr attr;  

    char buffer[1024]; 
    attr.mq_flags = 0; 
    attr.mq_curmsgs = 0;
    attr.mq_maxmsg = 10; 
    attr.mq_msgsize = 1024;
    

    mq = mq_open("/votemachine" , O_WRONLY | O_CREAT, 0666, &attr);
    if(mq == -1){
        perror("mq_open"); 
        exit(1); 
    }
    for(int i = 0; i<15; i++){
        printf("Enter username: "); 
        fgets(buffer, 1024, stdin); 

        if(mq_send(mq, buffer, sizeof(buffer), 0) == -1){
            perror("mq_send"); 
            exit(1); 
        } 
        printf("Candidates(type A B or C): \n"); 
        printf("Candidate A (John Smith): \n");
        printf("Candidate B (George Adam): \n");
        printf("Candidate C (Thomas Muller): \n");

        fgets(buffer, 1024, stdin); 
        if(mq_send(mq, buffer, sizeof(buffer), 0) == -1){
            perror("mq_send"); 
            exit(1); 
        } 


    }
    if(mq_close(mq) == -1){
        perror("mq_close"); 
        exit(1); 
    }
    return 0; 
}