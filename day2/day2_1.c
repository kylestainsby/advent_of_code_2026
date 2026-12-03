#include <stdio.h>
#define INPUT_LENGTH 1083
#define SEQUENCE_LENGTH 6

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

int distance_traveled(char *input) {
  int total = 0;
  int current = 0;
  int next = 0;
  for (int i = 0; i < INPUT_LENGTH; i++) {
    next = convert_char_to_sequence_index(input[i]);
    int diff = next - current;
    total += diff > 0 ? diff : diff + SEQUENCE_LENGTH;
    current = next;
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

int main() {
  int result = distance_traveled(input);
  printf("%d\n", result);
  return 0;
}
// 6493
