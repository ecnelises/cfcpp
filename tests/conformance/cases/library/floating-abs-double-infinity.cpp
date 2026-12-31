/* cf-test
purpose = "Return positive infinity for a negative infinite double."
clauses = ["c.math.abs"]
mode = "run"
result = 42
*/
#include <cmath>
#include <limits>
int main() {
  double v = -std::numeric_limits<double>::infinity();
  return std::isinf(std::abs(v)) && !std::signbit(std::abs(v)) ? 42 : 0;
}
