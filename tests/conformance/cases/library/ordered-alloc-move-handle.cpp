/* cf-test
purpose = "Discard an existing node on handle move assignment."
clauses = ["container.node.cons"]
mode = "run"
result = 42
hosted = true
*/
#include <set>
#include <functional>
#include <utility>
#include "node_allocator.hpp"
using Al = NodeAllocator<int>;
using V = std::set<int, std::less<int>, Al>;
int main() {
  NodeLog l;
  {
    Al a(l, 1), b(l, 2);
    V s({20, 22}, a);
    auto h = s.extract(20);
    auto i = s.extract(22);
    i = std::move(h);
    if (!h.empty() || i.value() != 20 || i.get_allocator() != a)
      return 2;
  }
  return l.ok() ? 42 : 1;
}
