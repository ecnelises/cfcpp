/* cf-test
purpose = "Move a propagating allocator with its buffer and free both buffers correctly."
clauses = ["string.cons","allocator.traits.types"]
mode = "run"
result = 42
hosted = true
*/
#include "text_allocator.hpp"
int main() {
  AllocationLog x, y;
  {
    Text<false, true> a(60, 'a', TrackingAllocator<char, false, true>{&x}),
        b(90, 'b', TrackingAllocator<char, false, true>{&y});
    b = std::move(a);
    if (b.get_allocator().state != &x || b.size() != 60 || b[0] != 'a')
      return 1;
  }
  return !x.live && !y.live ? 42 : 2;
}
