/* cf-test
purpose = "Allow integral promotion of an unsigned char."
clauses = ["c.math.abs", "conv.prom"]
mode = "run"
result = 42
*/
#include <cstdlib>
int main() {
  unsigned char v = 42;
  return std::abs(v);
}
