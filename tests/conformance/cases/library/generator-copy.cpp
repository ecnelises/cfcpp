/* cf-test
purpose = "Retain a separate copy of the lvalue until the next increment."
clauses = ["coro.generator.promise","coro.generator.iterator"]
mode = "run"
result = 42
hosted = true
years = [23,26]
*/
#include <generator>
std::generator<int> f(int &x) {
  co_yield x;
  co_yield x;
}
int main() {
  int n = 30;
  auto g = f(n);
  auto i = g.begin();
  n = 12;
  int v = *i;
  ++i;
  return v + *i;
}
