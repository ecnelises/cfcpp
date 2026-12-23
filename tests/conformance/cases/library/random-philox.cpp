/* cf-test
purpose = "Jump to the specified 10000th Philox outputs in both word widths."
clauses = ["rand.eng.philox", "rand.predef"]
years = [26]
mode = "run"
result = 42
hosted = true
*/
#include <random>
static_assert(__cpp_lib_philox_engine == 202406L);
int main() {
  std::philox4x32 a;
  std::philox4x64 b;
  a.discard(9999);
  b.discard(9999);
  return a() == 1955073260u && b() == 3409172418970261260ull ? 42 : 1;
}
