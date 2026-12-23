/* cf-test
purpose = "Relink an extracted node without reconstructing its value."
clauses = ["container.node","associative.reqmts"]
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
    int before = l.made, lost = l.lost;
    auto h = s.extract(22);
    V t(a);
    auto r = t.insert(std::move(h));
    if (!r.inserted || l.made != before || l.lost != lost)
      return 2;
  }
  return l.ok() ? 42 : 1;
}
