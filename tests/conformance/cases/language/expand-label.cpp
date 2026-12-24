/* cf-test
purpose = "Resolve jumps within the corresponding body instantiation"
clauses = ["stmt.expand", "stmt.label"]
mode = "run"
result = 42
years = [26]
*/
#include <array>
int main() {
  int sum = 0;
  template for (auto x : std::array{20, 22}) {
    if (x > 0)
      goto add;
    return 1;
  add:
    sum += x;
  }
  return sum;
}
