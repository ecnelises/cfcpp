/* cf-test
purpose = "Apply views::take to a non-terminating input generator."
clauses = ["coroutine.generator.overview","range.take"]
mode = "run"
result = 42
hosted = true
years = [23,26]
*/
#include <generator>
#include <ranges>
std::generator<int> f(int i) {
  while (true)
    co_yield i++;
}
int main() {
  int n = 0;
  for (int x : f(13) | std::views::take(3))
    n += x;
  return n;
}
