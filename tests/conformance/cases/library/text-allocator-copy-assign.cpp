/* cf-test
purpose = "Preserve the destination allocator when copy propagation is false."
clauses = ["string.cons","allocator.traits.types"]
mode = "run"
result = 42
hosted = true
*/
#include "text_allocator.hpp"
int main() {
  AllocationLog x, y;
  Text<> a(47, 'a', TrackingAllocator<char>{&x}),
      b(80, 'b', TrackingAllocator<char>{&y});
  b = a;
  return a == b && b.get_allocator().state == &y ? 42 : 1;
}
