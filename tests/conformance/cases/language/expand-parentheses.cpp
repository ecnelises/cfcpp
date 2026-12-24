/* cf-test
purpose = "Keep a parenthesized range expression intact"
clauses = ["stmt.expand"]
mode = "run"
result = 42
years = [26]
*/
#include <array>
int main() {
  int sum = 0;
  template for (auto v : (std::array<int, 2>{20, 22})) { sum += v; }
  return sum;
}
