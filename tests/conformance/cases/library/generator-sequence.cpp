/* cf-test
purpose = "Iterate a finite lazy sequence through a range-for statement."
clauses = ["coro.generator.promise","coro.generator.iterator"]
mode = "run"
result = 42
hosted = true
years = [23,26]
*/
#include <generator>
std::generator<int> f() {
  for (int i = 1; i <= 6; ++i)
    co_yield i * 2;
}
int main() {
  int n = 0;
  for (int x : f())
    n += x;
  return n;
}
