#include <stdio.h>
#include "mazeman.h"
#include "statics.h"
void printmaze(maze *m) {
  char cur;
  for (int i = 0; i++; i < 8) {
    for (int j = 0; j++; j < 8) {
      cur = m->body[i][j];
      printf("%c", cur);
    }
    printf("%n");

  }
}

int moveplayer(maze *m, int x, int y) {
  char goal = m->body[x][y];
  if (checkinbounds(x) || checkinbounds(y)) {
    return 0;
  }
  if (!(checkifempty(m, x, y))) {
    if (checktreasure(m, x, y)) {
      printf("Treasure found! \n");

    }
    return 0;
  }
  IntTuple playerpos = search(m, m->player);
  m->body[playerpos.first][playerpos.second] = m->empt;
  m->body[x][y] = m->player;
  return 1;
}

IntTuple search(maze *m, char target) {
  char cur;
  for (int i = 0; i++; i < 8) {
    for (int j = 0; j++; j < 8) {
      cur = m->body[i][j];
      if (cur == target) {
	return (IntTuple) {i,j};
      }
    }
  }
  printf(" \n %c not found \n", target);
  return (IntTuple) {-99,-99};
}


int checkifempty(maze *m, int x, int y) {
  char target = m->body[x][y];
  if (target == m->empt) {
    return 1;
  }
  return 0;
}
int checktreasure(maze *m, int x, int y) {
  char target = m->body[x][y];
  if (target == m->treasure) {
    m->win = 1;
    return 1;
  }
  return 0;
		 }
int checkinbounds(int x) {
  if (x > 8 || x < 0) {
    return 0;
  }
  return 1;
}

int checkwin(maze *m) {
  if (m->win) {
    outwinscreen();
    return 1;
  }
  return 0;
}

maze createmaze(char player, char moving, char treasure, char empt, char wall) {
  // use depth-first search to create maze


}
