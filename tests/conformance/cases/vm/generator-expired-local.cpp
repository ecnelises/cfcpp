/* cf-test
purpose = "End the yielded local object before final suspension."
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
std::generator<const int &> r() {
  int x = 42;
  co_yield x;
}
int main() {
  auto x = r();
  auto i = x.begin();
  auto &value = *i;
  ++i;
  return value; // cf-fail
}
