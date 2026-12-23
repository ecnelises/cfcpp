/* cf-test
purpose = "Move ownership out of a yielded rvalue reference."
clauses = ["coro.generator.promise"]
mode = "run"
result = 42
hosted = true
years = [23,26]
*/
#include <generator>
#include <memory>
std::generator<std::unique_ptr<int>> f() {
  auto x = std::make_unique<int>(42);
  co_yield std::move(x);
}
int main() {
  auto g = f();
  auto x = *g.begin();
  return *x;
}
