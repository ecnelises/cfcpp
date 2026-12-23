/* cf-test
purpose = "Destroy a detached set node through its original allocator."
clauses = ["container.node.dtor","container.node.observers"]
mode = "run"
result = 42
hosted = true
*/
#include <set>
#include <functional>
#include "node_allocator.hpp"
using Al = NodeAllocator<int>;
using V = std::set<int, std::less<int>, Al>;
int main() {
  NodeLog l;
  {
    Al a(l, 1), b(l, 2);
    V s({42}, a);
    auto h = s.extract(42);
    if (h.get_allocator() != a || h.value() != 42)
      return 2;
  }
  return l.ok() ? 42 : 1;
}
