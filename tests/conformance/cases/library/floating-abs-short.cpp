/* cf-test
purpose = "Promote a signed short to the integer overload."
clauses = ["c.math.abs", "conv.prom"]
mode = "run"
result = 42
*/
#include <cstdlib>
int main() {
  short v = -42;
  return std::abs(v);
}
