#include <stdio.h>
void win_decider(int biggest_index, int candidates[3]){
    int biggest = candidates[0];  
    for(int i = 1; i<3; i++){
        if(biggest < candidates[i]){
            biggest = candidates[i]; 
            biggest_index = i; 
        }
    }
    if(biggest_index == 0){
        printf("Candidate A won with %d votes!\n", biggest); 
    }else if(biggest_index == 1){
        printf("Candidate B won with %d votes!\n", biggest); 
    }else{
        printf("Candidate C won with %d votes!\n", biggest); 
    }
}