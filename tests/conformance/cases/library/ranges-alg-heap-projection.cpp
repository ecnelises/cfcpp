/* cf-test
purpose = "Apply the same projection to heap construction, checking and sorting."
clauses = ["alg.heap.operations"]
mode = "run"
result = 42
hosted = true
*/
#include <algorithm>
#include <type_traits>
#include <utility>
struct P {
  int key;
  int x;
};
int main() {
  P a[] = {{2, 1}, {40, 2}, {8, 3}};
  auto e = std::ranges::make_heap(a, {}, &P::key);
  if (!std::ranges::is_heap(a, {}, &P::key))
    return 1;
  std::ranges::sort_heap(a, {}, &P::key);
  return e == a + 3 ? a[0].key + a[2].key : 2;
}
