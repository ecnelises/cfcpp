/* cf-test
purpose = "Move assign an iterator and continue the source sequence."
clauses = ["coro.generator.iterator"]
mode = "run"
result = 42
hosted = true
years = [23,26]
*/
#include <generator>
std::generator<int> f() {
  co_yield 20;
  co_yield 22;
}
int main() {
  auto a = f();
  auto b = f();
  auto i = a.begin();
  auto j = b.begin();
  int value = *i;
  j = std::move(i);
  j++;
  return value + *j;
}
