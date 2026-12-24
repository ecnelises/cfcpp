/* cf-test
purpose = "Each list element deduces its own type and selects its own constexpr branch"
clauses = ["stmt.expand", "stmt.if"]
mode = "run"
result = 42
years = [26]
*/
#if __cpp_expansion_statements != 202506L
#error expansion statements
#endif
#include <type_traits>
constexpr int count() {
  int n = 0;
  template for (auto x : {
                    1,
                    2.0,
                    3L,
                }) {
    if constexpr (std::is_same_v<decltype(x), int>)
      n += 10;
    else if constexpr (std::is_same_v<decltype(x), double>)
      n += 20;
    else
      n += 12;
  }
  return n;
}
static_assert(count() == 42);
int main() { return count(); }
