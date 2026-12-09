#pragma once
#include <cstdlib>

inline int rand_range(int min, int max) {
  return std::rand() % (max - min + 1) + min;
}
