#ifndef MAZEMAN_H
#define MAZEMAN_H

typedef struct{
  int win;
  char player;
  char moving;
  char wall;
  char treasure;
  const char empt;
  char body[8][8];

}maze;

typedef struct {
    int first;
    int second;
} IntTuple;

void printmaze(maze *m);

IntTuple search(maze *m, char target);

int moveplayer(maze *m, int x, int y);

int checkifempty(maze *m, int x, int y);

int checkinbounds(int x);

int checkwin(maze *m);
int checktreasure(maze *m, int x, int y);

maze createmaze(char player, char moving, char treasure, char empt, char wall );

#endif
