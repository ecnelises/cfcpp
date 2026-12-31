/* cf-test
purpose = "Match a conversion to double in cmath."
clauses = ["c.math.abs", "class.conv.fct"]
mode = "run"
result = 42
*/
#include <cmath>
struct Input {
  operator double() const { return -42.0; }
};
int main() { return std::abs(Input{}) == 42.0 ? 42 : 0; }
