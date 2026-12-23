/* cf-test
purpose = "Check the first output and state transitions of minstd_rand0."
clauses = ["rand.predef", "rand.eng.lcong", "rand.req.eng"]
mode = "run"
result = 42
hosted = true
*/
#include <random>
using Engine = std::minstd_rand0;
static_assert(std::uniform_random_bit_generator<Engine>);
int main() {
  Engine engine;

  if (engine() != 16807ull)
    return 1;
  engine.seed();
  return engine == Engine() ? 42 : 5;
}
