/* cf-test
purpose = "Clear the sign of negative double zero."
clauses = ["c.math.abs"]
mode = "run"
result = 42
*/
#include <cmath>
#include <limits>
int main() {
  double v = -0.0;
  return std::signbit(std::abs(v)) ? 0 : 42;
}
