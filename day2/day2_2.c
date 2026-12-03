#include <stdio.h>
#include <string.h>
#define SEQUENCE_LENGTH 6
#define VALUE_MAX 10000

int convert_char_to_sequence_index(char input) {
  switch (input) {
  case 'r':
    return 0;
  case 'o':
    return 1;
  case 'y':
    return 2;
  case 'g':
    return 3;
  case 'b':
    return 4;
  case 'v':
    return 5;
  default:
    return 0;
  }
}

int max_with_rearrange(char *input) {
  int freq[6] = {0};
  int input_length = strlen(input);
  int total = 0;
  // Build our simple "hash set"
  for (int i = 0; i < input_length; i++) {
    int sequence_index = convert_char_to_sequence_index(input[i]);
    freq[sequence_index]++;
  }

  // Iterate backwards through the sequence (starting with Red)
  for (int i = SEQUENCE_LENGTH; i > 0; i--) {
    // Modulo used to wrap the index back to 0
    if (freq[i % SEQUENCE_LENGTH]) {
      total += (freq[i % SEQUENCE_LENGTH] - 1) * SEQUENCE_LENGTH;
      // Find the first present sequence value before i
      for (int j = i - 1; j > 0; j--) {
        if (freq[j]) {
          // Distance between elements when accounting for wrapping
          total += SEQUENCE_LENGTH - (i - j);
          break;
        }
      }
    }
  }

  // Add the travel distance for the first move from red
  for (int i = 0; i < SEQUENCE_LENGTH; i++) {
    if (freq[i]) {
      total += SEQUENCE_LENGTH - i;
      break;
    }
  }

  return total;
}

// Advent of Code input
char *input =
    "ooboyyvrobrvrbyrbovvorvvryyovvvbyroyooorbvrvvvyobbbbvoobyooyoyvovovbovyrby"
    "rbyoyvroooboobooovovyoorooryovbvyorrvyrvyybbbyboyvvooovybrbyobbybovvrvvroy"
    "vbyrryvvyboyyyvyobvrooorryroyrbovrorrorvovobvooyvobyoryyrboyvbyrvyvbvrbybv"
    "ovoyyyvoorroryrrvvoyryvoyyryvbyvrvobyobbvbovrvroyyoovvvboyoyvvorobvyoobyoy"
    "ovovbovrbrbyyvvvvbovbbvrrbovvyovyoorrobbvvvryrvvoooooobovvrrvyboobyobrbvrr"
    "vrbovryrvborybyvyroovvvrovbybyryoyooorroybyooyyvoyoroooovyvvybvrobvobyvbvo"
    "ybbboyvbbboybrvryrybooyryrvobrryybvobvyobobvovbbvbvoyovryvooybvbooboovyrro"
    "ovoyybyyvvyrovobyoobovrbvyoorovbooboroybyvrbbyrobyybyrbobvvooobovbooobrbov"
    "orvyrbrbbvooovyyooovvrbrovybvoyvroryborovoroovbbvvobrrybvrobvvrrrobvoobvob"
    "ovvroyrobvbovoovoyrovoboovyoovrybobrrooyovvrboryrooyyvyrobbovvboorvvrrooyy"
    "rvryvbbvbrroyryyyoovyoyyvvboyoybobyvrooyvvoyobooybybvbvoovbbrvyyorybobrvvo"
    "yvbrrybvbyobroyvrooyybbrvvbrovyybyvbovoovvbrbyvroovryrbbrbybyyorvoyryrbror"
    "vvyyyrvryvboyoyyyoyvvvbvrvorboooyyvrbrbybyvbovoyryyvorrybvvbovobvbrvyrvory"
    "ryyvoovbvyoorrrbbryvvvrovobrvbvrorvbbobyryorvvryvvryoovvbrbvrorbrroyorrbvy"
    "voyrrobrbbobyybboobyoovyvoobrbovyyyrroovyoyrvbr";

char *input2 = "roygbvroygbvroygbv";

char *input3 = "groovyyoyo";

char *input4 = "vrvbvg";

// Test cases to demonstrate some of the potential gaps between colors
char *test1 = "rogbv";
char *test2 = "rybv";
char *test3 = "rgbv";
char *test4 = "rbv";
char *test5 = "rgv";
char *test6 = "ryb";

// Test case for handling when we don't have an r in our sequence
char *test7 = "oygbv";

int main() {
  int result = max_with_rearrange(input2);
  printf("%d\n", result);
  return 0;
}
