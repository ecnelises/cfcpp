/* cf-test
purpose = "Resume the parent sequence when the child reaches final suspension."
clauses = ["coro.generator.promise","range.elementsof"]
mode = "run"
result = 42
hosted = true
years = [23,26]
*/
#include <generator>
std::generator<int> f(int i) {
  co_yield i;
  co_yield ++i;
}
std::generator<int> g() {
  co_yield 1;
  co_yield std::ranges::elements_of(f(20));
}
int main() {
  int n = 0;
  for (int x : g())
    n += x;
  return n;
}
