/* cf-test
purpose = "Reject begin on a moved-from generator."
clauses = ["coro.generator.members"]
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
  auto b = std::move(a);
  a.begin(); // cf-fail
}
