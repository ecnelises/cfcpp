/* cf-test
purpose = "Match a direct double argument through cmath."
clauses = ["c.math.abs"]
mode = "run"
result = 42
*/
#include <cmath>
int main() {
  double v = -42.0;
  return std::abs(v) == 42.0 ? 42 : 0;
}
