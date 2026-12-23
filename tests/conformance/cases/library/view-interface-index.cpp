/* cf-test
purpose = "Preserve element mutability through a shallow const view"
clauses = ["view.interface"]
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
int main() {
  int a[]{40, 2};
  const V x(a, 2);
  x[0] += x[1];
  return *x.data();
}
