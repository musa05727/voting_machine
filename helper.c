/*****
 * filename: helper.c 
 * Author: Musa Abdul Hamid 
 * Date: 12/10/26
 */
#include <stdio.h>

void win_decider(int biggest_index, int candidates[3]){
    char names[3][30] = {
        "John Smith",
        "George Adam",
        "Thomas Muller"
    };
    //current biggest
    int biggest = candidates[0];
    int tie = 0;

    for(int i = 1; i < 3; i++){
        if(biggest < candidates[i]){
            biggest = candidates[i];
            biggest_index = i;
        }
    }

    for(int i = 0; i < 3; i++){
        if(candidates[i] == biggest){
            tie++;
        }
    }

    if(tie > 1){
        printf("There is a tie between:\n");

        for(int i = 0; i < 3; i++){
            if(candidates[i] == biggest){
                printf("%s\n", names[i]);
            }
        }

        printf("Each received %d votes!\n", biggest);
    }else{
        printf("%s won with %d votes!\n",
               names[biggest_index], biggest);
    }
}