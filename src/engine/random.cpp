#include "random.h"

#include <raylib.h>

namespace engine {

// Raylib automatically seeds. We're fine.
int random_int(int min, int max) { return GetRandomValue(min, max); }

float random_float(float min, float max) {
  constexpr int steps = 10'000;
  const float fraction = static_cast<float>(random_int(0, steps)) / static_cast<float>(steps);
  return min + ((max - min) * fraction);
}

} // namespace engine
