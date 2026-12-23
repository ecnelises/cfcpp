/* cf-test
purpose = "Start with seed one and replay the C generator through both headers."
clauses = ["c.math.rand"]
mode = "run"
result = 42
hosted = true
*/
#include <cstdlib>
#include <stdlib.h>
static_assert(RAND_MAX >= 32767);
int main() {
  int first = std::rand();
  ::srand(1);
  if (first != ::rand())
    return 1;
  int values[32];
  std::srand(42);
  for (auto &v : values) {
    v = std::rand();
    if (v < 0 || v > RAND_MAX)
      return 2;
  }
  ::srand(42);
  for (int v : values)
    if (v != ::rand())
      return 3;
  return 42;
}
