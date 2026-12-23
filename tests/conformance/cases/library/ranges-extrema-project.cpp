/* cf-test
purpose = "Select complete records by projected keys with ties."
clauses = ["alg.min.max"]
mode = "run"
result = 42
hosted = true
*/
#include <algorithm>
#include <type_traits>
#include <functional>
#include <iterator>
struct V {
  int key;
  int x;
};
int main() {
  V a[] = {{1, 2}, {2, 1}, {1, 3}, {2, 40}};
  auto r = std::ranges::minmax(a, {}, &V::key);
  return r.min.x + r.max.x;
}
