/* cf-test
purpose = "Release all owned storage if construction exhausts the allocator budget."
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
    l.budget = 2;
    try {
      V s({1, 20, 22, 40, 41, 42}, a);
    } catch (const std::bad_alloc &) {
    }
  }
  return l.ok() ? 42 : 1;
}
