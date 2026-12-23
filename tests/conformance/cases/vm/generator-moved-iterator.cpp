/* cf-test
purpose = "Reject dereference of a moved-from generator iterator."
clauses = ["coro.generator.iterator"]
mode = "vm-ub"
code = "E.vm.ub.precondition"
years = [23,26]
*/
#include <generator>
std::generator<int> f() {
  co_yield 20;
  co_yield 22;
}
int main() {
  auto a = f();
  auto i = a.begin();
  auto j = std::move(i);
  return *i; // cf-fail
}
