/* cf-test
purpose = "Copy an equivalent-key group into explicit allocator storage."
clauses = ["multimap.cons"]
mode = "run"
result = 42
hosted = true
*/
#include <map>
#include <functional>
#include <utility>
#include "node_allocator.hpp"
using Al = NodeAllocator<std::pair<const int, int>>;
using V = std::multimap<int, int, std::less<int>, Al>;
int main() {
  NodeLog l;
  {
    Al a(l, 1), b(l, 2);
    V m({{1, 20}, {1, 22}}, a);
    V t(m, b);
    if (t.get_allocator().id != 2 || t.count(1) != 2)
      return 2;
  }
  return l.ok() ? 42 : 1;
}
