#include "statics.h"
#include <string.h>
#include "mazeman.h"
char player = 'P';
char empty = '#';
char wall = 'W';
char treasure = 'T';
char moving = 'J';

// Fill maze, return maze

int main() {
  int won = 0;
  maze outmaze = createmaze(player, moving, treasure, empty, wall);


  while (!won) {

    checkwin(&outmaze);
  }
  return 0;
}
