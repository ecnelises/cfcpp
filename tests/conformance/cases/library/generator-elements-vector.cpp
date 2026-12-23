/* cf-test
purpose = "Extend a temporary vector across a nested yield expression."
clauses = ["coro.generator.promise","range.elementsof"]
mode = "run"
result = 42
hosted = true
years = [23,26]
*/
#include <generator>
#include <vector>
std::generator<const int &> f() {
  co_yield std::ranges::elements_of(std::vector<int>{20, 22});
}
int main() {
  int n = 0;
  for (int y : f())
    n += y;
  return n;
}
