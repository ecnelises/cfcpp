/* cf-test
purpose = "Deduce an initializer list with const elements and a loop init-statement."
clauses = ["stmt.ranged", "dcl.spec.auto"]
mode = "run"
result = 42
hosted = true
*/
#include <initializer_list>
#include <type_traits>
constexpr int test() {
  int sum = 0;
  for (int bias = 2; const auto &v : {10, 12, 14}) {
    static_assert(std::is_same_v<decltype(v), const int &>);
    sum += v + bias;
  }
  return sum;
}
static_assert(test() == 42);
int main() { return test(); }
