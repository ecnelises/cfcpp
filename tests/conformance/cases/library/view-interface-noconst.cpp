/* cf-test
purpose = "Constrain away unsupported const accessors on a mutable-only range"
clauses = ["view.interface","temp.constr"]
mode = "run"
result = 42
hosted = true
*/
#include <ranges>
struct R : std::ranges::view_interface<R> {
  int *a;
  int *begin() { return a; }
  int *end() { return a + 1; }
};
template <class T>
concept HasConst = requires(const T &t) {
  t.front();
  t.size();
  t[0];
};
static_assert(!HasConst<R>);
int main() {
  int n = 42;
  R r{{}, &n};
  return r.front();
}
