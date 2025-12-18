#include <algorithm>
#include <charconv>
#include <iostream>
#include <print>
#include <string>
#include <string_view>
#include <vector>

struct Turn {
    char direction;
    int ticks;
};

int turn_dial(int dial, const Turn& turn) {
  int ticks = 0;
  if (turn.direction == 'L') {
    ticks = -turn.ticks;
  } else if (turn.direction == 'R') {
    ticks = turn.ticks;
  } else {
    return dial;
  }

  int result = dial + ticks;
  result = result % 100;
  if (result < 0) result += 100;
  return result;
}

int times_dial_turn_ticks_0(int dial, const Turn& turn) {
  // if we go right, and add dial value and turns,
  // we will go to or over zero if we the sum make it to or over 100, and it's multiples.
  // 50 + 60 = 110 is  once over 100 means once over 0
  // 70 + 320 = is over 3 multiples of 100 meaning 3 times over 0 (3 full turns and 70 + 20 reaching 90)
  //
  // if we go to the left, it's trickier and less intuitive to calculate,
  // so we can simply mirror the dial and turn to the right instead of left.
  //
  // this means if we are going from 5 to the left by 10 and end up on 95,
  // if would be the same as we were going right from 95 to 5, one time over 0
  // or if we were to go from 5 to the left by 5, it is same as we were going form 95 to a 5
  // going from 30, 320 turns to the left, means 3 full circles and then 30 - 20 = 10 (3x over zero)
  // it's the same as 70 + 320 which is 390 -> 3 mutiples of 100 (3 full circles) and going from 70 to 90.
  if (turn.direction == 'L') {
    dial = (100 - dial) % 100;
  }

  return (dial + turn.ticks) / 100;
}

inline Turn parse_line(std::string_view line) {
  char direction = line[0];

  int ticks;
  std::from_chars(line.data() + 1, line.data() + line.size(), ticks);

  return Turn{direction, ticks};
}

int main() {
  std::vector<Turn> turns;
  for (std::string line; std::getline(std::cin, line);) {
    if (line.empty())
      break;
    turns.push_back(parse_line(line));
  }

  int dial = 50;
  int turns_ending_up_on_0 = std::ranges::count_if(turns, [&](const Turn& turn) {
    dial = turn_dial(dial, turn);
    return dial == 0;
  });

  std::println("There are {} turns that hit 0", turns_ending_up_on_0);

  dial = 50;
  int ticks_pointing_zero = 0;
  for (const auto& turn : turns) {
    ticks_pointing_zero += times_dial_turn_ticks_0(dial, turn);
    dial = turn_dial(dial, turn);
  }

  std::println("There are {} clicks that are pointing to 0", ticks_pointing_zero);

  return 0;
}
