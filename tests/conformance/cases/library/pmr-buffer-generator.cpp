/* cf-test
purpose = "Use an external buffer and reject any fallback in a coroutine."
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
p::generator<int> f(std::allocator_arg_t, p::memory_resource *r) {
  co_yield 20;
  co_yield 22;
}
int main() {
  alignas(16) unsigned char storage[8192];
  p::monotonic_buffer_resource m(storage, sizeof(storage),
                                 p::null_memory_resource());
  int n = 0;
  for (auto x : f(std::allocator_arg, &m))
    n += x;
  return n;
}
