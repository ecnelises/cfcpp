/* cf-test
purpose = "Select a float conversion when cmath is the only header."
clauses = ["c.math.abs", "class.conv.fct"]
mode = "run"
result = 42
*/
#include <cmath>
struct Input {
  operator float() const { return -42.0f; }
};
int main() { return std::abs(Input{}) == 42.0f ? 42 : 0; }
