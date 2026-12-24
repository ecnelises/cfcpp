/* cf-test
purpose = "Take the begin iterator of an empty range"
clauses = ["stmt.expand"]
mode = "run"
result = 42
years = [26]
*/
#include <array>
int main() {
  int n = 42;
  template for (auto item : std::array<double, 0>{}) { n -= int(item); }
  return n;
}
