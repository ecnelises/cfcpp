/* cf-test
purpose = "Derive fill, replacement and removal values from iterator types."
clauses = ["alg.fill","alg.replace","alg.remove"]
mode = "run"
result = 42
hosted = true
years = [26]
*/
#include <algorithm>
#include <type_traits>
#include <functional>
#include <iterator>
struct V {
  int x;
  friend bool operator==(V, V) = default;
};
int main() {
  V a[3]{};
  std::ranges::fill(a, {2});
  std::ranges::replace(a, {2}, {40});
  a[1] = {2};
  auto r = std::ranges::remove(a, {2});
  return r.size() == 1 ? a[0].x + 2 : 1;
}
