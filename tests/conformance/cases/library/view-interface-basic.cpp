/* cf-test
purpose = "Mutate through front and query size during constant evaluation"
clauses = ["view.interface.members","range.view"]
mode = "run"
result = 42
hosted = true
*/
#include <ranges>
struct V : std::ranges::view_interface<V> {
  int *p;
  int n;
  constexpr V(int *x = nullptr, int m = 0) : p(x), n(m) {}
  constexpr int *begin() const { return p; }
  constexpr int *end() const { return p + n; }
};
static_assert(std::ranges::view<V>);
static_assert(std::ranges::contiguous_range<V>);
constexpr int f() {
  int a[]{16, 20};
  V x(a, 2);
  x.front() += 4;
  return x.back() + x.front() + x.size();
}
static_assert(f() == 42);
int main() { return f(); }
