/* cf-test
purpose = "Deduce the filter specialization and preserve the predicate and base."
clauses = ["range.filter.view"]
mode = "run"
result = 42
hosted = true
*/
#include <ranges>
#include <type_traits>
struct P {
  int n;
  bool operator()(int x) const { return x > n; }
};
int main() {
  int a[] = {1, 42};
  std::ranges::filter_view v(a, P{20});
  return v.pred().n == 20 && v.base()[0] == 1 ? *v.begin() : 1;
}
