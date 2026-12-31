/* cf-test
purpose = "Call the float overload after including only cstdlib."
clauses = ["c.math.abs", "cstdlib.syn"]
mode = "run"
result = 42
*/
#include <cstdlib>
int main() {
  float v = -42.0f;
  return std::abs(v) == 42.0f ? 42 : 0;
}
