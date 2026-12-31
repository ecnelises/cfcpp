/* cf-test
purpose = "Return positive infinity for an infinite long double of negative sign."
clauses = ["c.math.abs"]
mode = "run"
result = 42
*/
#include <cmath>
#include <limits>
int main() {
  long double v = -std::numeric_limits<long double>::infinity();
  return std::isinf(std::abs(v)) && !std::signbit(std::abs(v)) ? 42 : 0;
}
