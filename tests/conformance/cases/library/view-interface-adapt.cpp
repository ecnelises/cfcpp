/* cf-test
purpose = "Wrap mutable const iterators returned by a shallow view"
clauses = ["view.interface","range.access.cbegin","range.access.cend"]
mode = "run"
result = 42
hosted = true
years = [23,26]
*/
#include <ranges>
struct V : std::ranges::view_interface<V> {
  int *p;
  int n;
  constexpr V(int *x = nullptr, int m = 0) : p(x), n(m) {}
  constexpr int *begin() const { return p; }
  constexpr int *end() const { return p + n; }
};
int main() {
  int a[]{40, 2};
  V x(a, 2);
  static_assert(
      std::is_same_v<decltype(x.cbegin()), std::const_iterator<int *>>);
  return *x.cbegin() + (x.cend() - x.cbegin());
}
