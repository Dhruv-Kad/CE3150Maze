#include <stdio.h>
#include "statics.h"
void outmainmenu(){
	printf("===================");
	printf("\n");
	printf("     Treasure Hunt     ");
	printf("\n");
	printf("===================\n");
	printf("\n1. Start Game");
	printf("\n2. Instructions");
	printf("\n3. Difficulty");
	printf("\n4. High score");
	printf("\n5. Exit");
	printf("\n");
}
void outinstructions(){
    printf("================== ");
    printf("\n");
    printf("     Instructions     ");
    printf("\n");
	printf("===================\n");
	printf("\'Where-- where am I?\' \nThe moist air hits your face. You look around to realize that you've been snatched.\nSnatched out of your comfortable suburban existence into what appears to be a twisted imitation of an aztec temple, recreated underground. \nThere will be no mercy here, and you must escape. ");
	printf("\n\n");
	printf("Find the treasure (T) to escape. You are P; walls are W.\n");
	printf("Move with w (up), a (left), s (down), d (right), then Enter.\n");
	printf("Guardians (J) wander the halls. If one catches you, you lose.\n");
	printf("Type q during a game to give up and return to the menu.\n");
}

void outdiffmenu(){
	printf("===================\n");
	printf("\n");
	printf("     Select Difficulty     ");
	printf("\n");
	printf("===================\n");  
    printf("\n1. I'm a baby who enjoys easy games");
	printf("\n2. I'm a base level human being");
	printf("\n3. I'm a man's man with a working brain ");
	printf("\n");
}

int scoredisplay(const int best[], int count){
    int any = 0;
    printf("===================\n");
    printf("     High Scores (fewest moves)     ");
    printf("\n");
    printf("===================\n");
    for(int i = 0; i < count; i++){
        if(best[i] > 0){
            printf("Difficulty %d: %d moves\n", i + 1, best[i]);
            any = 1;
        }
    }
    if(!any){
        printf("No previous high scores\n");
    }
    return any;
}
void choiceincrement(int *selectint){
    (*selectint)++;
    printf("\n");
    printf("Choice: %d", (*selectint));
    printf("\n");
}
void choicedecrement(int *selectint){
    (*selectint)--;
    printf("\n");
    printf("Choice: %d", (*selectint));
    printf("\n");
}

void outwinscreen(){
	printf("===================\n");
	printf("\n");
	printf("     You Escaped!     ");
	printf("\n");
	printf("===================\n");
	printf("You grab the treasure and climb back into the daylight.\n");
}

void outlosescreen(){
	printf("===================\n");
	printf("\n");
	printf("     Caught!     ");
	printf("\n");
	printf("===================\n");
	printf("A temple guardian drags you back into the dark.\n");
}
