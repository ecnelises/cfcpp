/* cf-test
purpose = "Enforce the front precondition at the user call site"
clauses = ["view.interface.members"]
mode = "vm-ub"
code = "E.vm.ub.precondition"
cxx26 = {mode = "vm-policy", code = "E.vm.contract"}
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
  V x(a, 0);
  return x.front(); // cf-fail
}
