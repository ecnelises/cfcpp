/* cf-test
purpose = "Move an equivalent-key group to a different allocator."
clauses = ["multiset.cons"]
mode = "run"
result = 42
hosted = true
*/
#include <set>
#include <functional>
#include <utility>
#include "node_allocator.hpp"
using Al = NodeAllocator<int>;
using V = std::multiset<int, std::less<int>, Al>;
int main() {
  NodeLog l;
  {
    Al a(l, 1), b(l, 2);
    V s({20, 22, 22}, a);
    V t(std::move(s), b);
    if (t.get_allocator().id != 2 || t.count(22) != 2)
      return 2;
  }
  return l.ok() ? 42 : 1;
}
