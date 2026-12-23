/* cf-test
purpose = "Reject a second begin even if the generator has more values."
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
  auto x = f();
  x.begin();
  x.begin(); // cf-fail
}
