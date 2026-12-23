/* cf-test
purpose = "Order vectors lexicographically with a proper prefix."
clauses = ["vector.syn"]
mode = "run"
result = 42
hosted = true
*/
#include <vector>
#include <type_traits>
constexpr int f() {
  std::vector<int> a{21}, b{21, 1}, c{21};
  return a < b && c == a && b != c && c <= a ? 42 : 1;
}
static_assert(f() == 42);
int main() { return f(); }
