/* cf-test
purpose = "Convert a resource pointer in the leading allocator convention."
clauses = ["generator.syn","coro.generator.promise","mem.poly.allocator.ctor"]
mode = "run"
result = 42
hosted = true
years = [23,26]
*/
#include <memory>
#include <memory_resource>
namespace p = std::pmr;
#include <generator>
p::generator<int> f(std::allocator_arg_t, p::memory_resource *resource, int i) {
  co_yield i;
}
int main() {
  auto g = f(std::allocator_arg, p::new_delete_resource(), 42);
  return *g.begin();
}
