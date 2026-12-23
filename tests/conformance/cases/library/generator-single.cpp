/* cf-test
purpose = "Access a temporary yielded by a lazy generator."
clauses = ["coro.generator.promise","coro.generator.iterator"]
mode = "run"
result = 42
hosted = true
years = [23,26]
*/
#include <generator>
std::generator<int> f() { co_yield 42; }
int main() {
  auto g = f();
  auto i = g.begin();
  return *i;
}
