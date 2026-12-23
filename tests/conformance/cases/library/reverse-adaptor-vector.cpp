/* cf-test
purpose = "Write to a vector through a reverse iterator in a constant expression"
clauses = ["iterator.range","vector"]
mode = "run"
result = 42
hosted = true
*/
#include <iterator>
#include <vector>
constexpr int run() {
  std::vector<int> v{1, 2, 3};
  auto p = v.rbegin();
  *p = 40;
  return v.crend() - p == 3 ? *v.crbegin() + p[1] : 0;
}
static_assert(run() == 42);
int main() { return run(); }
