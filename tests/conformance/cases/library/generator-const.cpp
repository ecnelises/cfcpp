/* cf-test
purpose = "Bind const references to a parameter and a temporary."
clauses = ["coro.generator.promise","coro.generator.iterator"]
mode = "run"
result = 42
hosted = true
years = [23,26]
*/
#include <generator>
std::generator<const int &> f(int x) {
  co_yield x;
  co_yield 22;
}
int main() {
  int n = 0;
  for (const auto &i : f(20))
    n += i;
  return n;
}
