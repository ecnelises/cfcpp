/* cf-test
purpose = "Use contextual conversion to bool for empty and nonempty views"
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
  int a[]{42};
  V x(a, 1);
  V y(a, 0);
  if (x && !y && y.empty())
    return x.front();
  return 1;
}
