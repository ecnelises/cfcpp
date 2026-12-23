/* cf-test
purpose = "Check the first output and state transitions of knuth_b."
clauses = ["rand.predef", "rand.adapt.shuf", "rand.req.eng"]
mode = "run"
result = 42
hosted = true
*/
#include <random>
using Engine = std::knuth_b;
static_assert(std::uniform_random_bit_generator<Engine>);
int main() {
  Engine engine;

  if (engine() != 152607844ull)
    return 1;
  std::seed_seq seq{1, 2, 3, 4};
  Engine seeded(seq);
  if (seeded() != 764641667ull)
    return 2;
  auto copy = seeded;
  seeded.discard(7);
  if (seeded() != 1112241219ull)
    return 3;
  engine.seed(seq);
  engine();
  if (engine != copy)
    return 4;
  engine.seed();
  return engine == Engine() ? 42 : 5;
}
