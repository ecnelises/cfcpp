/* cf-test
purpose = "Use the supplied allocator instead of selecting one from the source."
clauses = ["set.cons"]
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
    V t(s, b);
    if (t.get_allocator().id != 2 || *t.begin() != 20)
      return 2;
  }
  return l.ok() ? 42 : 1;
}
