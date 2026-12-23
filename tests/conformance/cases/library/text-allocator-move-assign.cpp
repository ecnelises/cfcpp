/* cf-test
purpose = "Keep a non-propagating unequal allocator while replacing the characters by move assignment."
clauses = ["string.cons","allocator.traits.types"]
mode = "run"
result = 42
hosted = true
*/
#include "text_allocator.hpp"
int main() {
  AllocationLog x, y;
  {
    Text<> a(88, 'a', TrackingAllocator<char>{&x}),
        b(120, 'b', TrackingAllocator<char>{&y});
    b = std::move(a);
    if (b.size() != 88 || b[1] != 'a' || b.get_allocator().state != &y)
      return 1;
  }
  return !x.live && !y.live ? 42 : 2;
}
