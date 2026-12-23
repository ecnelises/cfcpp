/* cf-test
purpose = "Deduce classic algorithm values for braced list arguments."
clauses = ["alg.fill","alg.replace","alg.find","alg.count","alg.remove"]
mode = "run"
result = 42
hosted = true
years = [26]
*/
#include <algorithm>
#include <type_traits>
#include <functional>
#include <iterator>
#include <compare>
struct X {
  int n;
  bool operator==(const X &) const = default;
};
int main() {
  X a[3]{};
  std::fill(a, a + 3, {2});
  std::replace(a, a + 3, {2}, {40});
  a[2] = {2};
  auto p = std::find(a, a + 3, {2});
  auto n = std::count(a, p, {40});
  auto q = std::remove(a, a + 3, {2});
  return p == a + 2 && q == a + 2 ? a[0].n + n : 1;
}
