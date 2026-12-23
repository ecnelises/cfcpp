/* cf-test
purpose = "Materialize the iterator value rather than assigning through an input bit proxy."
clauses = ["partial.sum","vector.bool"]
mode = "run"
result = 42
hosted = true
*/
#include <numeric>
#include <functional>
#include <iterator>
#include <limits>
#include <type_traits>
#include <vector>
int main() {
  std::vector<bool> bits{true, false, true, true};
  int out[4];
  auto r = std::partial_sum(bits.begin(), bits.end(), out,
                            [](bool old, bool bit) { return old != bit; });
  return r == out + 4 && out[0] && out[1] && !out[2] && out[3] ? 42 : 1;
}
