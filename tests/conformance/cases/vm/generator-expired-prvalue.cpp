/* cf-test
purpose = "End the lifetime of a yielded temporary on increment."
clauses = ["coro.generator.iterator","basic.life"]
mode = "vm-ub"
code = "E.vm.ub.lifetime"
years = [23,26]
*/
#include <generator>
std::generator<int> f() {
  co_yield 20;
  co_yield 22;
}
int main() {
  auto g = f();
  auto i = g.begin();
  auto &&n = *i;
  ++i;
  return n; // cf-fail
}
