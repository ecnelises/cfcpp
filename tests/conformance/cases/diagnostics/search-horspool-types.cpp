/* cf-test
purpose = "Require identical value types for pattern and text iterators"
clauses = ["func.search.bmh"]
mode = "diagnose"
code = "E.static_assert"
*/
#include <functional>
int main() {
  int p[2]{};
  long a[4]{};
  std::boyer_moore_horspool_searcher s(p, p + 2);
  auto r = s(a, a + 4); // cf-fail
}
