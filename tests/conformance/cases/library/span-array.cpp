/* cf-test
purpose = "Class template argument deduction retains a built-in array bound."
clauses = ["span.deduct","span.cons"]
mode = "run"
result = 42
hosted = false
*/
#include <span>
int main() {
  int a[]{40, 2};
  std::span s(a);
  static_assert(decltype(s)::extent == 2);
  return s.front() + s.size();
}
