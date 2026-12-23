/* cf-test
purpose = "Iterate an iota_view nested in a generator."
clauses = ["coro.generator.promise","range.elementsof"]
mode = "run"
result = 42
hosted = true
years = [23,26]
*/
#include <generator>
#include <ranges>
std::generator<int> f() {
  co_yield std::ranges::elements_of(std::views::iota(13, 16));
}
int main() {
  int n = 0;
  for (int y : f())
    n += y;
  return n;
}
