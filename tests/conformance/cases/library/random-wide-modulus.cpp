/* cf-test
purpose = "Reduce products wider than 64 bits and skip affine recurrences."
clauses = ["rand.eng.lcong"]
mode = "run"
result = 42
hosted = true
*/
#include <random>
using Wide =
    std::linear_congruential_engine<unsigned long long, 18446744073709551546ull,
                                    18446744073709551460ull,
                                    18446744073709551557ull>;
using Wrap = std::linear_congruential_engine<unsigned, 1664525, 1013904223, 0>;
int main() {
  Wide engine(17);
  auto jumped = engine;
  jumped.discard(136);
  for (int i = 0; i < 136; ++i)
    engine();
  if (engine != jumped || jumped() != 6989779680617014020ull)
    return 1;
  Wrap wrap(17);
  wrap.discard(4294967296ull);
  return wrap == Wrap(17) ? 42 : 2;
}
