/* cf-test
purpose = "Flatten a recursive chain without dropping the intermediate values."
clauses = ["coro.generator.promise","range.elementsof"]
mode = "run"
result = 42
hosted = true
years = [23,26]
*/
#include <generator>
std::generator<int> f(int n) {
  if (n)
    co_yield std::ranges::elements_of(f(n - 1));
  co_yield n * 2;
}
int main() {
  int n = 0;
  for (int x : f(6))
    n += x;
  return n;
}
