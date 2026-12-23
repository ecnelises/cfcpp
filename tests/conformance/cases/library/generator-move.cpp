/* cf-test
purpose = "Keep an iterator across move construction and move assignment."
clauses = ["coro.generator.members"]
mode = "run"
result = 42
hosted = true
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
  auto b = std::move(a);
  auto c = f();
  c = std::move(b);
  int n = *i;
  ++i;
  return n + *i;
}
