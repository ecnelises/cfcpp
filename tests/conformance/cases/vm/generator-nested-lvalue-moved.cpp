/* cf-test
purpose = "Check the move from a named child in the new lvalue overload."
clauses = ["coro.generator.promise"]
mode = "vm-ub"
code = "E.vm.ub.precondition"
years = [26]
*/
#include <generator>
std::generator<int> f() {
  co_yield 20;
  co_yield 22;
}
std::generator<int> g() {
  auto x = f();
  co_yield std::ranges::elements_of(x);
  x.begin(); // cf-fail
}
int main() {
  for (int x : g()) {
  }
  return 0;
}
