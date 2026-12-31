/* cf-test
purpose = "Prefer a direct double result from a conversion function."
clauses = ["c.math.abs", "class.conv.fct"]
mode = "run"
result = 42
*/
#include <cstdlib>
struct Input {
  operator double() const { return -42.0; }
};
int main() { return std::abs(Input{}) == 42.0 ? 42 : 0; }
