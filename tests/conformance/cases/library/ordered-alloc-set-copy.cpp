/* cf-test
purpose = "Select a new allocator when copy constructing a set."
clauses = ["set.cons","container.requirements.general"]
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
    V s({20, 22}, a);
    V t = s;
    if (t.get_allocator().id != 2 || t.size() != 2)
      return 2;
  }
  return l.ok() ? 42 : 1;
}
