/* cf-test
purpose = "Propagate a root exception to the loop increment."
clauses = ["coro.generator.promise","coro.generator.iterator"]
mode = "run"
result = 42
hosted = true
years = [23,26]
*/
#include <generator>
std::generator<int> f() {
  co_yield 2;
  throw 40;
}
int main() {
  int n = 0;
  try {
    for (int x : f())
      n += x;
  } catch (int y) {
    n += y;
  }
  return n;
}
