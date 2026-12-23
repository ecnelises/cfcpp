/* cf-test
purpose = "Require initial suspension when moving a child into an awaitable."
clauses = ["coro.generator.promise"]
mode = "vm-ub"
code = "E.vm.ub.precondition"
years = [23,26]
*/
#include <generator>
std::generator<int> f() {
  co_yield 20;
  co_yield 22;
}
std::generator<int> g() {
  auto x = f();
  auto i = x.begin();
  co_yield std::ranges::elements_of(std::move(x)); // cf-fail
}
int main() {
  auto x = g();
  x.begin();
}
