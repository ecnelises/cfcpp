/* cf-test
purpose = "Keep the existing mapping after allocation throws."
clauses = ["associative.reqmts.except","map.modifiers"]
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
    V m({{1, 42}}, a);
    l.budget = 0;
    try {
      m.try_emplace(2, 5);
      return 2;
    } catch (const std::bad_alloc &) {
    }
    if (m.size() != 1 || m.at(1) != 42)
      return 3;
  }
  return l.ok() ? 42 : 1;
}
