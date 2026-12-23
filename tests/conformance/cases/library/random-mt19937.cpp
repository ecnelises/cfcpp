/* cf-test
purpose = "Check the first output and state transitions of mt19937."
clauses = ["rand.predef", "rand.eng.mers", "rand.req.eng"]
mode = "run"
result = 42
hosted = true
*/
#include <random>
using Engine = std::mt19937;
static_assert(std::uniform_random_bit_generator<Engine>);
int main() {
  Engine engine;

  if (engine() != 3499211612ull)
    return 1;
  std::seed_seq seq{1, 2, 3, 4};
  Engine seeded(seq);
  if (seeded() != 2103621173ull)
    return 2;
  auto copy = seeded;
  seeded.discard(7);
  if (seeded() != 890619097ull)
    return 3;
  engine.seed(seq);
  engine();
  if (engine != copy)
    return 4;
  engine.seed();
  return engine == Engine() ? 42 : 5;
}
