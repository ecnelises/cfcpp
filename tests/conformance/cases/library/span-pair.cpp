/* cf-test
purpose = "Two pointers deduce a dynamic view over their half-open interval."
clauses = ["span.deduct","span.cons"]
mode = "run"
result = 42
hosted = false
*/
#include <span>
int main() {
  int a[]{40, 2};
  std::span s(a, a + 2);
  static_assert(decltype(s)::extent == std::dynamic_extent);
  return *s.begin() + s.size();
}
