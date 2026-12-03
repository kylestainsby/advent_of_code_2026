#include <stdio.h>
#include <string.h>
#define SEQUENCE_LENGTH 6
#define VALUE_MAX 10000

int freq[6] = {0};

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
  int input_length = strlen(input);
  int total = 0;
  int values_present = 5;
  for (int i = 0; i < input_length; i++) {
    int sequence_index = convert_char_to_sequence_index(input[i]);
    freq[sequence_index]++;
  }

  // This specifically works for the actual aoc input but not every case
  for (int i = 0; i < SEQUENCE_LENGTH; i++) {
    if (freq[i]) {
      total += (freq[i] - 1) * 6;
      total += 5;
    }
  }

  return total;
}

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

// xxoxxx
// xoxoxx
// xooxxx
// xoooxx
// xooxox
// xoxoxo

int main() {
  int result = max_with_rearrange(input);
  printf("%d\n", result);
  return 0;
}
// 6493
