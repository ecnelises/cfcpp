/* cf-test
purpose = "Observe move assignments in reverse order on bidirectional input."
clauses = ["alg.shift"]
mode = "run"
result = 42
hosted = true
years = [23,26]
reference_requires = {__cpp_lib_shift = 202202}
*/
#include <algorithm>
#include <type_traits>
#include <functional>
#include <iterator>
struct V {
  static inline int seen = 0;
  int x;
  V &operator=(V &&other) {
    seen = 10 * seen + other.x;
    x = other.x;
    return *this;
  }
  V(V &&) = default;
  V(int n) : x(n) {}
};
int main() {
  V a[] = {1, 2, 3, 4, 5};
  auto t = std::ranges::shift_right(a, 2);
  return V::seen == 321 && t.size() == 3 && a[2].x == 1 && a[4].x == 3 ? 42 : 1;
}
