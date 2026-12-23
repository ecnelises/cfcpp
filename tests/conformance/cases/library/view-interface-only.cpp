/* cf-test
purpose = "Allow random access on a view without const traversal"
clauses = ["view.interface","range.range"]
mode = "run"
result = 42
hosted = true
*/
#include <ranges>
struct V : std::ranges::view_interface<V> {
  int a[2];
  int *begin() { return a; }
  int *end() { return a + 2; }
};
static_assert(!std::ranges::range<const V>);
int main() {
  V v{{}, {40, 2}};
  return v[0] + v[1];
}
