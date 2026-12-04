#include <stdio.h>
#include <string.h>
#define SQ_WIDTH 141
// #define SQ_WIDTH 5
// char *input = "...........##...##.......";
int test[SQ_WIDTH][SQ_WIDTH] = {{0, 1, 0, 0, 1},
                                {0, 0, 0, 0, 0},
                                {0, 0, 0, 0, 0},
                                {0, 1, 0, 0, 1},
                                {0, 0, 0, 0, 0}};

// int input2[SQ_WIDTH][SQ_WIDTH] = {{0, 1, 0, 0, 1},
//                                   {1, 1, 0, 0, 0},
//                                   {1, 1, 0, 0, 0},
//                                   {0, 1, 0, 0, 1},
//                                   {0, 0, 0, 0, 0}};
//
// int input3[SQ_WIDTH][SQ_WIDTH] = {{0, 1, 0, 0, 1},
//                                   {1, 1, 0, 0, 0},
//                                   {1, 1, 0, 0, 0},
//                                   {1, 1, 0, 0, 1},
//                                   {0, 0, 0, 0, 0}};

//.#..#
//.....
//.....
//.#..#
//.....

// [0][0]  [0][1]
// [1][0]  [1][1]
//
// [0][0]  [0][2]
// [2][0]  [2][2]
// Increment our square distance by one
// Check if square
// Exit when we hit square width
//
//

int input[SQ_WIDTH][SQ_WIDTH];
// char buffer[SQ_WIDTH];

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
        // printf(".");
        input[line_count][i] = 0;
      } else if (buffer[i] == '#') {
        // printf("#");
        input[line_count][i] = 1;
      } else {
        // We should never actually hit a newline if our bounds are correct
        printf("new line?");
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

  for (int i = bound; i < SQ_WIDTH - bound; i++) {
    if (grid[row][col + i] && grid[row + i][col] && grid[row + i][col + i]) {
      count++;
    }
  }
  return count;
}

int count_squares_total(int grid[SQ_WIDTH][SQ_WIDTH]) {
  int total = 0;
  for (int row = 0; row < SQ_WIDTH; row++) {
    for (int col = 0; col < SQ_WIDTH; col++) {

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
