/* cf-test
purpose = "A fixed view rejects an oversized compile-time subspan."
clauses = ["span.sub"]
mode = "diagnose"
code = "E.static_assert"
*/
#include <span>
int main() {
  int a[2]{};
  std::span s(a);
  auto z = s.subspan<1, 2>(); // cf-fail
  return z.size();
}
