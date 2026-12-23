/* cf-test
purpose = "Modify an external object through an lvalue generator."
clauses = ["coro.generator.promise","coro.generator.iterator"]
mode = "run"
result = 42
hosted = true
years = [23,26]
*/
#include <generator>
std::generator<int &> f(int &i) { co_yield i; }
int main() {
  int n = 30;
  for (auto &x : f(n))
    x += 12;
  return n;
}
