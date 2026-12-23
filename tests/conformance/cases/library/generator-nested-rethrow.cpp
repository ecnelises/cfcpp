/* cf-test
purpose = "Propagate a nested exception from the root increment."
clauses = ["coro.generator.promise","range.elementsof"]
mode = "run"
result = 42
hosted = true
years = [23,26]
*/
#include <generator>
std::generator<int> f() {
  co_yield 20;
  throw 22;
}
std::generator<int> g() { co_yield std::ranges::elements_of(f()); }
int main() {
  int n = 0;
  try {
    for (int x : g())
      n += x;
  } catch (int x) {
    n += x;
  }
  return n;
}
