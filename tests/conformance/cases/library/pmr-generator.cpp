/* cf-test
purpose = "Use the default memory resource for a pmr generator."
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
p::generator<int> f() { co_yield 42; }
int main() {
  auto g = f();
  return *g.begin();
}
