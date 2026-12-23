/* cf-test
purpose = "Rethrow a nested exception inside the yielding coroutine."
clauses = ["coro.generator.promise","range.elementsof"]
mode = "run"
result = 42
hosted = true
years = [23,26]
*/
#include <generator>
std::generator<int> f() {
  co_yield 19;
  throw 21;
}
std::generator<int> g() {
  try {
    co_yield std::ranges::elements_of(f());
  } catch (int n) {
    if (n != 21)
      throw;
  }
  co_yield 23;
}
int main() {
  int n = 0;
  for (int x : g())
    n += x;
  return n;
}
