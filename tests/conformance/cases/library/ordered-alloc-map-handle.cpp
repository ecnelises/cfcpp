/* cf-test
purpose = "Destroy a detached mapped node through its original allocator."
clauses = ["container.node.dtor","container.node.observers"]
mode = "run"
result = 42
hosted = true
*/
#include <map>
#include <functional>
#include <utility>
#include "node_allocator.hpp"
using Al = NodeAllocator<std::pair<const int, int>>;
using V = std::map<int, int, std::less<int>, Al>;
int main() {
  NodeLog l;
  {
    Al a(l, 1), b(l, 2);
    V m(a);
    m.emplace(1, 42);
    auto p = m.extract(1);
    if (p.get_allocator() != a || p.mapped() != 42)
      return 2;
  }
  return l.ok() ? 42 : 1;
}
