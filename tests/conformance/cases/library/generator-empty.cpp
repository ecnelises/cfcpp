/* cf-test
purpose = "Return the end sentinel after an immediate co_return."
clauses = ["coro.generator.promise","coro.generator.iterator"]
mode = "run"
result = 42
hosted = true
years = [23,26]
*/
#include <generator>
std::generator<int> f() { co_return; }
int main() {
  auto g = f();
  auto it = g.begin();
  return it == g.end() ? 42 : 1;
}
