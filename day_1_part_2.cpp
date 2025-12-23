#include <cmath>
#include <cstdint>
#include <cstdlib>
#include <forward_list>
#include <iostream>

int main(int argc, char **argv) {
  // This keeps track of our lock turns
  std::forward_list<int32_t> track{};

  // Magnitude of the lock turn
  int32_t current_combination;

  // Direction of the lock turn
  char turn;

  // Now take in lock turns
  while (!std::cin.eof()) {
    std::cin >> turn >> current_combination;

    // Check here where the turn is towards
    switch (turn) {
    case 'L': {
      track.emplace_front(current_combination);
      break;
    }
    case 'R': {
      track.emplace_front(-current_combination);
      break;
    }
    default: {
      break;
    }
    }
  }

  // Forward lists emplace at the front and should be reversed
  track.reverse();

  int32_t element_last = track.front();
  track.pop_front();

  // Count zeros
  uint32_t amount_zeros = 0;

  // Accumulate
  for (const int32_t element : track) {
    int32_t distance = element - element_last;

    // FIXME for tomorrow, I need to think how to do this
    if (distance > 0) {
      while (distance > 0) {
        amount_zeros++;
        distance -= 100;
      }
    } else if (distance < 0) {
      while (distance < 0) {
        amount_zeros++;
        distance += 100;
      }
    }

    element_last = element;
  }

  // This is the lock's password
  std::cout << amount_zeros << std::endl;

  return EXIT_SUCCESS;
}