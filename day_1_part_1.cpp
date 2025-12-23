#include <cstdint>
#include <cstdlib>
#include <forward_list>
#include <functional>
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

  // Lock accumulator starts at 50
  int32_t accumulator = 50;

  // Count zeros
  uint32_t amount_zeros = 0;

  // Accumulate
  for (const int32_t element : track) {
    // Accumulator has to be a remainder of 100

    // Think of it as a rotation
    // There would only be 100 notches for rotation then
    accumulator += element;
    accumulator %= 100;

    // We've hit zero, so increment the password...
    if (accumulator == 0) {
      amount_zeros++;
    }
  }

  // This is the lock's password
  std::cout << amount_zeros << std::endl;

  return EXIT_SUCCESS;
}