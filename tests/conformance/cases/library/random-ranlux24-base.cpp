/* cf-test
purpose = "Check the first output and state transitions of ranlux24_base."
clauses = ["rand.predef", "rand.eng.sub", "rand.req.eng"]
mode = "run"
result = 42
hosted = true
*/
#include <random>
using Engine = std::ranlux24_base;
static_assert(std::uniform_random_bit_generator<Engine>);
int main() {
  Engine engine;

  if (engine() != 15039276ull)
    return 1;
  std::seed_seq seq{1, 2, 3, 4};
  Engine seeded(seq);
  if (seeded() != 11753192ull)
    return 2;
  auto copy = seeded;
  seeded.discard(7);
  if (seeded() != 8831631ull)
    return 3;
  engine.seed(seq);
  engine();
  if (engine != copy)
    return 4;
  engine.seed();
  return engine == Engine() ? 42 : 5;
}
