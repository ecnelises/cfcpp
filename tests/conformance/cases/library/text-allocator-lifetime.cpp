/* cf-test
purpose = "Release each allocated buffer and omit allocator character construction and destruction hooks."
clauses = ["string.require","allocator.traits.members"]
mode = "run"
result = 42
hosted = true
*/
#include "text_allocator.hpp"
int main() {
  AllocationLog x;
  {
    Text<> s(64, 'a', TrackingAllocator<char>{&x});
    s.resize(120);
    s.shrink_to_fit();
    if (s.size() != 120 || s[63] != 'a' || s[64] != '\0' ||
        s.get_allocator().state != &x)
      return 1;
  }
  return x.live == 0 && x.allocated == x.frees && x.hooks == 0 ? 42 : 2;
}
