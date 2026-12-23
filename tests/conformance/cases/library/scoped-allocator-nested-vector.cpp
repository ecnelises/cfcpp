/* cf-test
purpose = "Construct a vector in another vector with different allocator types."
clauses = ["allocator.adaptor.members","vector.cons"]
mode = "run"
result = 42
hosted = true
*/
#include <scoped_allocator>
#include <memory>
#include <vector>
using V = std::vector<int>;
using A = std::scoped_allocator_adaptor<std::allocator<V>, std::allocator<int>>;
int main() {
  std::vector<V, A> v;
  v.emplace_back(2, 21);
  return v[0][0] + v[0][1];
}
