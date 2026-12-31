/* cf-test
purpose = "Accept a class convertible to float after including cstdlib."
clauses = ["c.math.abs", "class.conv.fct"]
mode = "run"
result = 42
*/
#include <cstdlib>
struct Input {
  operator float() const { return -42.0f; }
};
int main() { return std::abs(Input{}) == 42.0f ? 42 : 0; }
