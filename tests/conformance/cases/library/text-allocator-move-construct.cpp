/* cf-test
purpose = "An allocator-extended move constructor uses the supplied unequal allocator."
clauses = ["string.cons"]
mode = "run"
result = 42
hosted = true
*/
#include "text_allocator.hpp"
int main() {
  AllocationLog x, y;
  Text<> a(90, 'a', TrackingAllocator<char>{&x});
  Text<> b(std::move(a), TrackingAllocator<char>{&y});
  return b.get_allocator().state == &y && b.size() == 90 && b.back() == 'a' ? 42
                                                                            : 1;
}
