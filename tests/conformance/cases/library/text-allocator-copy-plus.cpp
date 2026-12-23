/* cf-test
purpose = "Select a copy resource for lvalue concatenation and retain the rvalue resource."
clauses = ["string.op.plus","allocator.traits.members"]
mode = "run"
result = 42
hosted = true
*/
#include "text_allocator.hpp"
int main() {
  AllocationLog x, y;
  x.copy = &y;
  Text<> a("a", TrackingAllocator<char>{&x});
  auto b = a + "b";
  auto c = "b" + a;
  auto d = std::move(a) + "d";
  return b.get_allocator().state == &y && c.get_allocator().state == &y &&
                 d.get_allocator().state == &x && b == "ab" && c == "ba" &&
                 d == "ad"
             ? 42
             : 1;
}
