/* cf-test
purpose = "Keep the overload when cmath precedes cstdlib."
clauses = ["c.math.abs"]
mode = "run"
result = 42
*/
#include <cmath>
#include <cstdlib>
struct Input {
  operator double() const { return -42.0; }
};
int main() { return std::abs(Input{}) == 42.0 ? 42 : 0; }
