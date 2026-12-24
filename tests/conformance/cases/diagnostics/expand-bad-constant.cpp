/* cf-test
purpose = "Reject reading runtime input in a constant iteration variable"
clauses = ["stmt.expand"]
mode = "diagnose"
code = "E.constexpr"
years = [26]
*/
#include <array>
int f(int n) {
  std::array<int, 2> a{n, n};
  template for (constexpr int x : a) { // cf-fail
    return x;
  }
  return 0;
}
