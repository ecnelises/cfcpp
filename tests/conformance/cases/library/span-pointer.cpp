/* cf-test
purpose = "A pointer and a runtime count construct a dynamic view."
clauses = ["span.cons","span.obs"]
mode = "run"
result = 42
hosted = false
*/
#include <span>
int main() {
  int a[]{40, 2};
  std::span<int> s(a, 2);
  return s[0] + s.size();
}
