/* cf-test
purpose = "Keep element references when yielding a built-in array."
clauses = ["coro.generator.promise","range.elementsof"]
mode = "run"
result = 42
hosted = true
years = [23,26]
*/
#include <generator>
std::generator<int &> f(int (&a)[3]) { co_yield std::ranges::elements_of(a); }
int main() {
  int x[] = {10, 12, 14};
  for (auto &y : f(x))
    y += 2;
  return x[0] + x[1] + x[2];
}
