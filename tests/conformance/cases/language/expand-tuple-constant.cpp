/* cf-test
purpose = "Use constexpr tuple elements as array bounds"
clauses = ["stmt.expand", "dcl.struct.bind"]
mode = "run"
result = 42
years = [26]
*/
#include <tuple>
#include <type_traits>
constexpr int f() {
  constexpr std::tuple<int, long> t{20, 22};
  int sum = 0;
  template for (constexpr auto x : t) { sum += sizeof(char[x]); }
  return sum;
}
static_assert(f() == 42);
int main() { return f(); }
