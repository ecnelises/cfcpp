/* cf-test
purpose = "Match a conversion to long double in cmath."
clauses = ["c.math.abs", "class.conv.fct"]
mode = "run"
result = 42
*/
#include <cmath>
struct Input {
  operator long double() const { return -42.0L; }
};
int main() { return std::abs(Input{}) == 42.0L ? 42 : 0; }
