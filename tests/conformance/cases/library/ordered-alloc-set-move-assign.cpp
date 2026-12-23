/* cf-test
purpose = "Transfer values between unequal nonpropagating set allocators."
clauses = ["container.requirements.general"]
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
    V s({20, 22}, a), t({1}, b);
    t = std::move(s);
    if (t.get_allocator().id != 2 || t.size() != 2)
      return 2;
  }
  return l.ok() ? 42 : 1;
}
