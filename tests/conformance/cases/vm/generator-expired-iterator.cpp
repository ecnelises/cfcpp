/* cf-test
purpose = "Catch dereference of an iterator into a destroyed generator."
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
  auto i = f().begin();
  return *i; // cf-fail
}
