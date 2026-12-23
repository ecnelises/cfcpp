/* cf-test
purpose = "Replace a propagating copy allocator while returning previous storage to its owner."
clauses = ["string.cons","allocator.traits.types"]
mode = "run"
result = 42
hosted = true
*/
#include "text_allocator.hpp"
int main() {
  AllocationLog x, y;
  {
    Text<true> a(88, 'a', TrackingAllocator<char, true>{&x}),
        b(90, 'b', TrackingAllocator<char, true>{&y});
    b = a;
    if (b != a || b.get_allocator().state != &x)
      return 1;
  }
  return !x.live && !y.live ? 42 : 2;
}
