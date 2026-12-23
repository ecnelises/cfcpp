/* cf-test
purpose = "Check counter order, carries, skipping, and partial block restoration."
clauses = ["rand.eng.philox", "rand.req.eng"]
years = [26]
mode = "run"
result = 42
hosted = true
*/
#include <random>
#include <sstream>
#include <version>
using Engine = std::philox4x32;
static_assert(Engine::multipliers[1] == 0xd2511f53u);
static_assert(Engine::round_consts[0] == 0x9e3779b9u);
int main() {
  Engine a(0), b(0);
  a.set_counter({0, 0, 0, 0xffffffffu});
  a.discard(3);
  a();
  b.set_counter({0, 0, 1, 0});
  if (a != b || a() != b())
    return 1;
  std::stringstream stream;
  stream << a;
  b.seed();
  stream >> b;
  if (stream.fail() || a != b || a() != b())
    return 2;
  a.discard(13);
  for (int i = 0; i < 13; ++i)
    b();
  return a == b && a() == b() ? 42 : 3;
}
