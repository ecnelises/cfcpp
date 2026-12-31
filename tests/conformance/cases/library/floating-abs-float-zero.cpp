/* cf-test
purpose = "Clear the sign of negative float zero."
clauses = ["c.math.abs"]
mode = "run"
result = 42
*/
#include <cmath>
#include <limits>
int main() {
  float v = -0.0;
  return std::signbit(std::abs(v)) ? 0 : 42;
}
