/* cf-test
purpose = "Replace the allocator when assigning propagating node handles."
clauses = ["container.node.cons"]
mode = "run"
result = 42
hosted = true
*/
#include <map>
#include <functional>
#include <utility>
#include "node_allocator.hpp"
using Al =
    NodeAllocator<std::pair<const int, int>, std::pair<const int, int>, true>;
using V = std::map<int, int, std::less<int>, Al>;
int main() {
  NodeLog l;
  {
    Al a(l, 1), b(l, 2);
    V m({{1, 20}}, a), n({{2, 22}}, b);
    auto h = m.extract(1);
    auto j = n.extract(2);
    j = std::move(h);
    if (!h.empty() || j.mapped() != 20 || j.get_allocator() != a)
      return 2;
  }
  return l.ok() ? 42 : 1;
}
