/* cf-test
purpose = "Apply a two-word round and wrap a narrow counter."
clauses = ["rand.eng.philox"]
years = [26]
mode = "run"
result = 42
hosted = true
*/
#include <random>
using Engine = std::philox_engine<unsigned, 4, 2, 1, 7, 5>;
int main() {
  Engine engine(19);
  engine.set_counter({31, 15});
  if (engine() != (6 ^ 3 ^ 15) || engine() != 9)
    return 1;
  Engine start(3);
  if (engine != start)
    return 2;
  start.discard(0xffffffffffffffffull);
  start();
  return start == engine ? 42 : 3;
}
