/* cf-test
purpose = "Propagate the allocator on map move assignment."
clauses = ["container.requirements.general"]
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
    V m({{1, 20}, {2, 22}}, a), t({{1, 2}}, b);
    t = std::move(m);
    if (t.get_allocator().id != 1 || t.at(2) != 22)
      return 2;
  }
  return l.ok() ? 42 : 1;
}
