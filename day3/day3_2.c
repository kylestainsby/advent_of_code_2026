// Partial solution for Day 3 Part 2
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define SQ_WIDTH 141

#define CAPACITY 1024

int input[SQ_WIDTH][SQ_WIDTH];

typedef struct Coord {
  int row;
  int col;
} Coord;

Coord coord_buffer[4]; // 4 sets of x, y coordinates
char key_buffer[8];

// String hashmap implementation:
typedef struct Entry {
  char *key;
  int val;
  struct Entry *next;
} Entry;

Entry *table[CAPACITY];

int compare_row(const void *a, const void *b) {
  const Coord *pa = (const Coord *)a;
  const Coord *pb = (const Coord *)b;
  return pa->row - pb->row;
}

int compare_col_tiebreak(const void *a, const void *b) {
  const Coord *pa = (const Coord *)a;
  const Coord *pb = (const Coord *)b;
  if (pa->row == pb->row) {
    return pa->col - pb->col;
  } else {
    return 0;
  }
}

void sort_coords_and_convert_to_str() {
  // coord_buffer[0] = *coord1;
  // coord_buffer[1] = *coord2;
  // coord_buffer[2] = *coord3;
  // coord_buffer[3] = *coord4;

  // Highest items first
  qsort(key_buffer, 4, sizeof(Coord), compare_row);
  // Left most items next as tie breaker for when items are on the same row
  qsort(key_buffer, 4, sizeof(Coord), compare_col_tiebreak);

  for (int i = 0; i < 4; i++) {
    key_buffer[i] = coord_buffer[i].row;
    key_buffer[i + 1] = coord_buffer[i].col;
  }
}

unsigned int hash(const char *key) {
  unsigned int h = 0;
  while (*key)
    h = h * 31 + (unsigned char)*key++;
  return h % CAPACITY;
}

void put(const char *key, int val) {
  unsigned int i = hash(key);
  for (Entry *e = table[i]; e; e = e->next)
    if (strcmp(e->key, key) == 0) {
      e->val = val;
      return;
    }
  Entry *e = malloc(sizeof(Entry));
  e->key = strdup(key);
  e->val = val;
  e->next = table[i];
  table[i] = e;
}

int *get(const char *key) {
  unsigned int i = hash(key);
  for (Entry *e = table[i]; e; e = e->next)
    if (strcmp(e->key, key) == 0)
      return &e->val;
  return NULL;
}

int parse_array_from_input_file() {
  int line_count = 0;
  FILE *fp = fopen("input.txt", "r");
  printf("Opening file\n");
  if (fp == NULL) {
    printf("Unable to open file.");
    return 1;
  }
  char buffer[200];
  while (fgets(buffer, sizeof(buffer), fp)) {
    // The extra 1 is for the newline char
    for (int i = 0; i < SQ_WIDTH; i++) {
      if (buffer[i] == '.') {
        input[line_count][i] = 0;
      } else if (buffer[i] == '#') {
        input[line_count][i] = 1;
      } else {
        break;
      }
    }
    line_count++;
  }

  fclose(fp);

  return 0;
}

int count_squares_from_coord(int grid[SQ_WIDTH][SQ_WIDTH], int row, int col) {
  int count = 0;
  if (!grid[row][col]) {
    return 0;
  }

  int bound = row > col ? row : col;

  for (int i = 1; i < SQ_WIDTH - bound; i++) {
    // Probably not correct but this puts a loop in the right place
    // We need a constant modification to rotate the square, AND
    // Detection of hitting the original orientation
    for (int j = 0; j < SQ_WIDTH - bound; j++) {
      coord_buffer[0].row = 0;
      coord_buffer[0].col = 0;
      coord_buffer[1].row = 0;
      coord_buffer[1].col = 0;
      coord_buffer[2].row = 0;
      coord_buffer[2].col = 0;
      coord_buffer[3].row = 0;
      coord_buffer[3].col = 0;

      // Need to do check with j modifier on every iteration
      if (grid[row][col + i] && grid[row + i][col] && grid[row + i][col + i]) {
        // Do something
      }
    }
  }
  return count;
}

int count_squares_total(int grid[SQ_WIDTH][SQ_WIDTH]) {
  int total = 0;
  for (int row = 0; row < SQ_WIDTH - 1; row++) {
    for (int col = 0; col < SQ_WIDTH - 1; col++) {
      total += count_squares_from_coord(grid, row, col);
    }
  }
  return total;
}

int main() {
  parse_array_from_input_file();
  int result = count_squares_total(input);
  printf("Total: %d\n", result);
  return 0;
}
