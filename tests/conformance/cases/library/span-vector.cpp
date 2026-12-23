/* cf-test
purpose = "A borrowed contiguous container creates a dynamic view."
clauses = ["span.cons","span.deduct"]
mode = "run"
result = 42
hosted = true
*/
#include <span>
#include <vector>
int main() {
  std::vector<int> a{40, 2};
  std::span s(a);
  return s[0] + s[1];
}
