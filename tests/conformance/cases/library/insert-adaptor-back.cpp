/* cf-test
purpose = "Copy into a dynamically growing sequence through a back inserter"
clauses = ["back.inserter","back.insert.iter.ops","alg.copy"]
mode = "run"
result = 42
hosted = true
*/
#include <iterator>
#include <algorithm>
#include <vector>
constexpr int f() {
  std::vector<int> v;
  int a[] = {13, 29};
  auto r = std::copy(a, a + 2, std::back_inserter(v));
  *r++ = 0;
  return v.size() == 3 ? v[0] + v[1] : 0;
}
static_assert(f() == 42);
int main() { return f(); }
