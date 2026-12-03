#include <stdio.h>
#include <stdlib.h>
#include "mazeman.h"
#include "statics.h"

void printmaze(maze *m) {
  for (int i = 0; i < m->size; i++) {
    for (int j = 0; j < m->size; j++) {
      printf("%c", m->body[i][j]);
    }
    printf("\n");
  }
}

int moveplayerdir(maze *m, char dir) {
  IntTuple pos = search(m, m->player);
  int x = pos.first, y = pos.second;

  switch (dir) {
  case 'w': case 'U': x--; break;
  case 's': case 'D': x++; break;
  case 'a': case 'L': y--; break;
  case 'd': case 'R': y++; break;
  default: return MOVE_INVALID;
  }
  return moveplayer(m, x, y);
}

int moveplayer(maze *m, int x, int y) {
  if (!checkinbounds(m, x) || !checkinbounds(m, y)) {
    return MOVE_BLOCKED;
  }
  if (m->body[x][y] == m->moving) {
    m->lost = 1;
    m->moves++;
    return MOVE_OK;
  }
  if (!checkifempty(m, x, y)) {
    if (checktreasure(m, x, y)) {
      m->moves++;
      printf("Treasure found! \n");
      return MOVE_OK;
    }
    return MOVE_BLOCKED;
  }
  IntTuple playerpos = search(m, m->player);
  m->body[playerpos.first][playerpos.second] = m->empt;
  m->body[x][y] = m->player;
  m->moves++;
  return MOVE_OK;
}

void moveobstacles(maze *m) {
  static const int dirs[4][2] = {{-1, 0}, {1, 0}, {0, -1}, {0, 1}};

  for (int k = 0; k < m->numobstacles; k++) {
    int x = m->obstacles[k].first;
    int y = m->obstacles[k].second;

    int options[4];
    int count = 0;
    for (int d = 0; d < 4; d++) {
      int nx = x + dirs[d][0];
      int ny = y + dirs[d][1];
      if (checkinbounds(m, nx) && checkinbounds(m, ny) &&
          (m->body[nx][ny] == m->empt || m->body[nx][ny] == m->player)) {
        options[count++] = d;
      }
    }
    if (count == 0) {
      continue;
    }

    int d = options[rand() % count];
    int nx = x + dirs[d][0];
    int ny = y + dirs[d][1];
    if (m->body[nx][ny] == m->player) {
      m->lost = 1;
    }
    m->body[x][y] = m->empt;
    m->body[nx][ny] = m->moving;
    m->obstacles[k] = (IntTuple){nx, ny};
  }
}

IntTuple search(maze *m, char target) {
  for (int i = 0; i < m->size; i++) {
    for (int j = 0; j < m->size; j++) {
      if (m->body[i][j] == target) {
        return (IntTuple){i, j};
      }
    }
  }
  printf(" \n %c not found \n", target);
  return (IntTuple){-99, -99};
}

int checkifempty(maze *m, int x, int y) {
  return m->body[x][y] == m->empt;
}

int checktreasure(maze *m, int x, int y) {
  if (m->body[x][y] == m->treasure) {
    m->win = 1;
    return 1;
  }
  return 0;
}

int checkinbounds(maze *m, int x) {
  return x >= 0 && x < m->size;
}

int checkwin(maze *m) {
  if (m->win) {
    outwinscreen();
    return 1;
  }
  return 0;
}

int checklose(maze *m) {
  if (m->lost) {
    outlosescreen();
    return 1;
  }
  return 0;
}

static void carve(maze *m, int x, int y) {
  int dirs[4][2] = {{-2, 0}, {2, 0}, {0, -2}, {0, 2}};

  for (int i = 3; i > 0; i--) {
    int r = rand() % (i + 1);
    int tx = dirs[i][0], ty = dirs[i][1];
    dirs[i][0] = dirs[r][0];
    dirs[i][1] = dirs[r][1];
    dirs[r][0] = tx;
    dirs[r][1] = ty;
  }

  for (int i = 0; i < 4; i++) {
    int nx = x + dirs[i][0];
    int ny = y + dirs[i][1];
    if (checkinbounds(m, nx) && checkinbounds(m, ny) && m->body[nx][ny] == m->wall) {
      m->body[x + dirs[i][0] / 2][y + dirs[i][1] / 2] = m->empt;
      m->body[nx][ny] = m->empt;
      carve(m, nx, ny);
    }
  }
}

static void placeobstacle(maze *m) {
  for (int tries = 0; tries < 1000; tries++) {
    int x = rand() % m->size;
    int y = rand() % m->size;
    if (x + y >= m->size / 2 + 2 && m->body[x][y] == m->empt) {
      m->body[x][y] = m->moving;
      m->obstacles[m->numobstacles++] = (IntTuple){x, y};
      return;
    }
  }
}

maze createmaze(int size, int numobstacles, char player, char moving,
                char treasure, char empt, char wall) {
  maze m = {0};
  if (size > MAX_MAZE_SIZE) size = MAX_MAZE_SIZE;
  if (size < 3) size = 3;
  if (numobstacles > MAX_OBSTACLES) numobstacles = MAX_OBSTACLES;

  m.size = size;
  m.player = player;
  m.moving = moving;
  m.treasure = treasure;
  m.empt = empt;
  m.wall = wall;

  for (int i = 0; i < size; i++) {
    for (int j = 0; j < size; j++) {
      m.body[i][j] = wall;
    }
  }

  m.body[0][0] = empt;
  carve(&m, 0, 0);

  int last = (size - 1) & ~1;
  m.body[0][0] = player;
  m.body[last][last] = treasure;

  for (int k = 0; k < numobstacles; k++) {
    placeobstacle(&m);
  }
  return m;
}
