/* cf-test
purpose = "Return each element by value for an explicit non-reference Ref."
clauses = ["coro.generator.promise","coro.generator.iterator"]
mode = "run"
result = 42
hosted = true
years = [23,26]
*/
#include <generator>
std::generator<int, int> f(int x) {
  co_yield x;
  co_yield 22;
}
int main() {
  int n = 0;
  for (int i : f(20))
    n += i;
  return n;
}
