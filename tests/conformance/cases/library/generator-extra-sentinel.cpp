/* cf-test
purpose = "Rewrite reversed comparisons with the default sentinel."
clauses = ["coro.generator.iterator"]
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
  auto g = f();
  auto i = g.begin();
  int n = 0;
  while (std::default_sentinel != i) {
    n += *i;
    i++;
  }
  return n;
}
