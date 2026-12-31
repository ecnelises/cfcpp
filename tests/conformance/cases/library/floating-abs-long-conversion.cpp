/* cf-test
purpose = "Convert a class to long double for the cstdlib overload."
clauses = ["c.math.abs", "class.conv.fct"]
mode = "run"
result = 42
*/
#include <cstdlib>
struct Input {
  operator long double() const { return -42.0L; }
};
int main() { return std::abs(Input{}) == 42.0L ? 42 : 0; }
