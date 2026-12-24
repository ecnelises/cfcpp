/* cf-test
purpose = "Determine the distance independently of runtime array elements"
clauses = ["stmt.expand", "stmt.ranged"]
mode = "run"
result = 42
years = [26]
*/
#include <array>
int f(int n) {
  std::array<int, 3> a{20, n, 10};
  int sum = 0;
  template for (auto &v : a) { sum += ++v; }
  return sum;
}
int main() { return f(9); }
