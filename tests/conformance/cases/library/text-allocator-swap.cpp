/* cf-test
purpose = "Exchange the selected resources and contents when allocator swap propagation is true."
clauses = ["string.swap","allocator.traits.types"]
mode = "run"
result = 42
hosted = true
*/
#include "text_allocator.hpp"
int main() {
  AllocationLog x, y;
  {
    Text<false, false, true> a(73, 'a',
                               TrackingAllocator<char, false, false, true>{&x}),
        b(4, 'b', TrackingAllocator<char, false, false, true>{&y});
    a.swap(b);
    if (a.get_allocator().state != &y || b.get_allocator().state != &x ||
        a != "bbbb" || b.size() != 73)
      return 1;
  }
  return !x.live && !y.live ? 42 : 2;
}
