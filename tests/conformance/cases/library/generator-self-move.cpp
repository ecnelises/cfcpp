/* cf-test
purpose = "Swap a generator with its own by-value move argument."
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
  a = std::move(a);
  int n = *i;
  i++;
  return n + *i;
}
