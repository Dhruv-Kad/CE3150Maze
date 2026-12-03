#include "statics.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include "mazeman.h"
char player = 'P';
char empty = '#';
char wall = 'W';
char treasure = 'T';
char moving = 'J';

#define NUM_DIFFICULTIES 3

static const int diffsize[NUM_DIFFICULTIES] = {7, 11, 15};
static const int diffobstacles[NUM_DIFFICULTIES] = {0, 1, 2};

// TBI (move)

static int playgame(int difficulty) {
  maze m = createmaze(diffsize[difficulty - 1], diffobstacles[difficulty - 1],
                      player, moving, treasure, empty, wall);

  while (1) {
    printf("\n");
    printmaze(&m);
    printf("Moves: %d\n", m.moves);
    printf("Move (w/a/s/d, q to quit): ");

    int c = EOF; // TBI (move)
    if (c == EOF) {
      return -1;
    }
    if (c == 'q') {
      return 0;
    }

    int result = moveplayerdir(&m, (char)c);
    if (result == MOVE_INVALID) {
      printf("Use w, a, s or d.\n");
      continue;
    }
    if (result == MOVE_BLOCKED) {
      printf("A wall blocks your way.\n");
      continue;
    }

    if (checkwin(&m)) {
      printf("You escaped in %d moves.\n", m.moves);
      return m.moves;
    }
    if (!m.lost) {
      moveobstacles(&m);
    }
    if (m.lost) {
      printf("\n");
      printmaze(&m);
      checklose(&m);
      return 0;
    }
  }
}

int main() {
  int difficulty = 1;
  int best[NUM_DIFFICULTIES] = {0};
  srand((unsigned)time(NULL));

  while (1) {
    printf("\n");
    outmainmenu();
    printf("\nDifficulty: %d   Choice: ", difficulty);

    int c = EOF; // TBI (move)
    if (c == EOF || c == '5') {
      break;
    }

    switch (c) {
    case '1': {
      int moves = playgame(difficulty);
      if (moves < 0) {
        return 0;
      }
      if (moves > 0 && (best[difficulty - 1] == 0 || moves < best[difficulty - 1])) {
        best[difficulty - 1] = moves;
        printf("New high score!\n");
      }
      break;
    }
    case '2':
      printf("\n");
      outinstructions();
      break;
    case '3': {
      printf("\n");
      outdiffmenu();
      printf("Choice: ");
      int d = 0; // TBI (move)
      if (d >= '1' && d < '1' + NUM_DIFFICULTIES) {
        difficulty = d - '0';
        printf("Difficulty set to %d (%dx%d maze).\n", difficulty,
               diffsize[difficulty - 1], diffsize[difficulty - 1]);
      } else {
        printf("Difficulty unchanged.\n");
      }
      break;
    }
    case '4':
      printf("\n");
      scoredisplay(best, NUM_DIFFICULTIES);
      break;
    default:
      printf("Pick 1-5.\n");
      break;
    }
  }
  printf("Goodbye.\n");
  return 0;
}
