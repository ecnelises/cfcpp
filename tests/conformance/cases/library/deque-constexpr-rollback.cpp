/* cf-test
purpose = "Restore the saved deque iterator after catching an append exception in constant evaluation."
clauses = ["deque.modifiers","expr.const"]
mode = "run"
result = 42
hosted = true
years = [26]
reference_requires = {__cpp_lib_constexpr_deque = 202502}
*/
#include <deque>
struct Item {
  int n;
  constexpr Item(int v) : n(v) {
    if (v < 0)
      throw v;
  }
};
constexpr int check() {
  std::deque<Item> d;
  d.emplace_front(42);
  auto saved = d.begin();
  int a[69]{};
  a[68] = -1;
  try {
    d.append_range(a);
  } catch (int error) {
    if (error == -1 && d.begin() == saved && d.size() == 1)
      return saved->n;
  }
  return 0;
}
static_assert(check() == 42);
int main() { return check(); }
