/* cf-test
purpose = "Use select_on_container_copy_construction unless a copy allocator is provided."
clauses = ["string.cons","allocator.traits.members"]
mode = "run"
result = 42
hosted = true
*/
#include "text_allocator.hpp"
int main() {
  AllocationLog x, y;
  x.copy = &y;
  Text<> a(84, 'b', TrackingAllocator<char>{&x});
  Text<> b = a;
  Text<> c(a, TrackingAllocator<char>{&x});
  return a == b && b == c && b.get_allocator().state == &y &&
                 c.get_allocator().state == &x
             ? 42
             : 1;
}
