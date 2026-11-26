#include <stdio.h>
#include <string.h>
char player = 'P';
char empty = '#';
char wall = 'W';
char treasure = 'T';
char moving = 'J';
char outmainmenu(){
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
	
}
void outinstructions(){
    printf("================== ");
    printf("\n");
    printf("     Instructions     ");
    printf("\n");
	printf("===================\n");
	printf("\'Where-- where am I?\' \nThe moist air hits your face. You look around to realize that you've been snatched.\nSnatched out of your comfortable suburban existence into what appears to be a twisted imitation of an aztec temple, recreated underground. \nThere will be no mercy here, and you must escape. ");
	printf("\n");
}

char outdiffmenu(){
	printf("===================\n");
	printf("\n");
	printf("     Select Difficulty     ");
	printf("\n");
	printf("===================\n");  
    printf("\n1. I'm a baby who enjoys easy games");
	printf("\n2. I'm a base level human being");
	printf("\n3. I'm a man's man with a ");
	printf("\n");
    
}

int scoredisplay(char any){
    printf("\n");
    if(any - '0' == 0){
        printf("No prevvious high scores");
    }
    printf("The last high score was %d", any);
    printf("\n");
    return 1;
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
// Fill maze, return maze

char mazecreate(){
    return 'a';

}

int mazeupdate(){

}



int main(){
    int keepit = 4;
	outinstructions();
	outdiffmenu();
    

	scoredisplay(keepit);
	return 1;
}
