/* cf-test
purpose = "Transfer nonduplicates between sets without constructing new values."
clauses = ["associative.reqmts"]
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
    V s({1, 20, 22}, a), t({1}, a);
    int made = l.made, lost = l.lost;
    t.merge(s);
    if (l.made != made || l.lost != lost || t.size() != 3 || s.size() != 1)
      return 2;
  }
  return l.ok() ? 42 : 1;
}
