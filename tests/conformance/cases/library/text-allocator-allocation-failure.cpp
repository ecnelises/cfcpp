/* cf-test
purpose = "Leave the sequence and its capacity unchanged if growing the string fails."
clauses = ["string.require","string.append"]
mode = "run"
result = 42
hosted = true
*/
#include "text_allocator.hpp"
int main() {
  AllocationLog x;
  Text<> s(77, 'a', TrackingAllocator<char>{&x});
  auto cap = s.capacity();
  x.fail = true;
  try {
    s.append(cap + 1, 'b');
  } catch (const std::bad_alloc &) {
    return s.size() == 77 && s[0] == 'a' && s[77] == 0 && s.capacity() == cap
               ? 42
               : 1;
  }
  return 2;
}
