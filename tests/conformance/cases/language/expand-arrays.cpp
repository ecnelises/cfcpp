/* cf-test
purpose = "Preserve array extents in enumerated references"
clauses = ["stmt.expand"]
mode = "run"
result = 42
years = [26]
*/
#include <array>
constexpr int f() {
  const int a[] = {1, 2, 3};
  int sum = 0;
  template for (const auto &v : {a, a}) { sum += sizeof(v); }
  return sum;
}
int main() { return f() + 18; }
