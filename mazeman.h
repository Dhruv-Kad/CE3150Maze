#ifndef MAZEMAN_H
#define MAZEMAN_H

#define MAX_MAZE_SIZE 15
#define MAX_OBSTACLES 4

typedef struct {
    int first;
    int second;
} IntTuple;

typedef struct{
  int win;
  int lost;
  int size;
  int moves;
  char player;
  char moving;
  char wall;
  char treasure;
  char empt;
  int numobstacles;
  IntTuple obstacles[MAX_OBSTACLES];
  char body[MAX_MAZE_SIZE][MAX_MAZE_SIZE];

}maze;

#define MOVE_INVALID -1
#define MOVE_BLOCKED 0
#define MOVE_OK 1

void printmaze(maze *m);

IntTuple search(maze *m, char target);

int moveplayerdir(maze *m, char dir);

int moveplayer(maze *m, int x, int y);

void moveobstacles(maze *m);

int checkifempty(maze *m, int x, int y);

int checkinbounds(maze *m, int x);

int checkwin(maze *m);
int checklose(maze *m);
int checktreasure(maze *m, int x, int y);

maze createmaze(int size, int numobstacles, char player, char moving,
                char treasure, char empt, char wall);

#endif
