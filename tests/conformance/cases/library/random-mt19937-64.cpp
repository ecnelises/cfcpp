/* cf-test
purpose = "Check the first output and state transitions of mt19937_64."
clauses = ["rand.predef", "rand.eng.mers", "rand.req.eng"]
mode = "run"
result = 42
hosted = true
*/
#include <random>
using Engine = std::mt19937_64;
static_assert(std::uniform_random_bit_generator<Engine>);
int main() {
  Engine engine;

  if (engine() != 14514284786278117030ull)
    return 1;
  std::seed_seq seq{1, 2, 3, 4};
  Engine seeded(seq);
  if (seeded() != 9587114359441678441ull)
    return 2;
  auto copy = seeded;
  seeded.discard(7);
  if (seeded() != 12688724838873935384ull)
    return 3;
  engine.seed(seq);
  engine();
  if (engine != copy)
    return 4;
  engine.seed();
  return engine == Engine() ? 42 : 5;
}
