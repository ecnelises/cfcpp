/* cf-test
purpose = "Keep the overload when cstdlib precedes cmath."
clauses = ["c.math.abs"]
mode = "run"
result = 42
*/
#include <cstdlib>
#include <cmath>
struct Input {
  operator float() const { return -42.0f; }
};
int main() { return std::abs(Input{}) == 42.0f ? 42 : 0; }
