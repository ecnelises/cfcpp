/* cf-test
purpose = "Adapt a span whose reference type differs in cv-qualification."
clauses = ["coro.generator.promise","range.elementsof"]
mode = "run"
result = 42
hosted = true
years = [23,26]
*/
#include <generator>
#include <span>
std::generator<const int &> f(std::span<int> a) {
  co_yield std::ranges::elements_of(a);
}
int main() {
  int x[] = {20, 22};
  int n = 0;
  for (int y : f(x))
    n += y;
  return n;
}
