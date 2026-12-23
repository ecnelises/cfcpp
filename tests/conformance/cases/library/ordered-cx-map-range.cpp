/* cf-test
purpose = "Deduce a tagged range of pairs in a constant expression."
clauses = ["map.cons"]
mode = "run"
result = 42
hosted = true
years = [26]
*/
#include <map>
#include <utility>
constexpr int f() {
  std::pair<int, int> a[] = {{1, 20}, {2, 22}};
  std::map m(std::from_range, a);
  return m.begin()->second + m.rbegin()->second;
}
static_assert(f() == 42);
int main() { return f(); }
