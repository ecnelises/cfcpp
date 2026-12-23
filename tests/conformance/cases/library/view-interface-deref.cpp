/* cf-test
purpose = "Preserve references returned by back in a const view"
clauses = ["view.interface.members"]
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
constexpr int f() {
  int a[]{18, 22};
  const V x(a, 2);
  x.back() += 2;
  return *x.data() + x.back();
}
static_assert(f() == 42);
int main() { return f(); }
