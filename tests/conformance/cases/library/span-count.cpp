/* cf-test
purpose = "The ordinary integer count guide deduces dynamic extent."
clauses = ["span.deduct"]
mode = "run"
result = 42
hosted = false
*/
#include <span>
int main() {
  int a[]{40, 2};
  std::span s(a, 2);
  static_assert(decltype(s)::extent == std::dynamic_extent);
  return s[0] + s[1];
}
