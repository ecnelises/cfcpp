/* cf-test
purpose = "Grow a vector using a polymorphic allocator."
clauses = ["mem.poly.allocator.mem","mem.poly.allocator.ctor"]
mode = "run"
result = 42
hosted = true
*/
#include <memory>
#include <memory_resource>
namespace p = std::pmr;
#include <vector>
int main() {
  p::vector<int> v;
  v.push_back(12);
  v.push_back(30);
  return v[0] + v[1];
}
