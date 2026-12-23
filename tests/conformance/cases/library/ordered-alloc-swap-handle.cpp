/* cf-test
purpose = "Swap extracted values and allocator states as one unit."
clauses = ["container.node.modifiers"]
mode = "run"
result = 42
hosted = true
*/
#include <set>
#include <functional>
#include "node_allocator.hpp"
using Al = NodeAllocator<int, int, true>;
using V = std::set<int, std::less<int>, Al>;
int main() {
  NodeLog l;
  {
    Al a(l, 1), b(l, 2);
    V s({20}, a), t({22}, b);
    auto h = s.extract(20);
    auto i = t.extract(22);
    h.swap(i);
    if (i.value() != 20 || h.get_allocator() != b || i.get_allocator() != a)
      return 2;
  }
  return l.ok() ? 42 : 1;
}
