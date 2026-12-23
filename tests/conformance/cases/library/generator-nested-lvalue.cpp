/* cf-test
purpose = "Yield all values of a named lvalue generator."
clauses = ["coro.generator.promise","range.elementsof"]
mode = "run"
result = 42
hosted = true
years = [23,26]
*/
#include <generator>
std::generator<int> f() { co_yield 20; }
std::generator<int> g() {
  auto x = f();
  co_yield std::ranges::elements_of(x);
  co_yield 22;
}
int main() {
  int n = 0;
  for (int x : g())
    n += x;
  return n;
}
