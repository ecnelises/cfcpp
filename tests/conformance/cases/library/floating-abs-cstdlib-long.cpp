/* cf-test
purpose = "Pass a negative long double through cstdlib."
clauses = ["c.math.abs", "cstdlib.syn"]
mode = "run"
result = 42
*/
#include <cstdlib>
int main() {
  long double v = -42.0L;
  return std::abs(v) == 42.0L ? 42 : 0;
}
