/* cf-test
purpose = "Transfer between different generator types with the same yielded type."
clauses = ["coro.generator.promise","range.elementsof"]
mode = "run"
result = 42
hosted = true
years = [23,26]
*/
#include <generator>
std::generator<int &&, int> f() { co_yield 20; }
std::generator<int> g() {
  co_yield std::ranges::elements_of(f());
  co_yield 22;
}
int main() {
  int n = 0;
  for (int x : g())
    n += x;
  return n;
}
