/* cf-test
purpose = "Select a new allocator when copy constructing a map."
clauses = ["map.cons","container.requirements.general"]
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
    V m({{1, 20}, {2, 22}}, a);
    V t = m;
    if (t.get_allocator().id != 2 || t.at(2) != 22)
      return 2;
  }
  return l.ok() ? 42 : 1;
}
