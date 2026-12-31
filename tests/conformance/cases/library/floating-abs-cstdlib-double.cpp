/* cf-test
purpose = "Select double from the cstdlib overload set."
clauses = ["c.math.abs", "cstdlib.syn"]
mode = "run"
result = 42
*/
#include <cstdlib>
int main() {
  double v = -42.0;
  return std::abs(v) == 42.0 ? 42 : 0;
}
