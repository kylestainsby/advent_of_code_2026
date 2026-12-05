#include <stdio.h>
#include <string.h>
#define SQ_WIDTH 141

int input[SQ_WIDTH][SQ_WIDTH];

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
    if (grid[row][col + i] && grid[row + i][col] && grid[row + i][col + i]) {
      printf("Adding: row: %d col: %d i: %d sq width - bound: %d \n", row, col,
             i, SQ_WIDTH - bound);
      count++;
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
