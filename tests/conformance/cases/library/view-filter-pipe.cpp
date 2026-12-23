/* cf-test
purpose = "Bind a predicate and visit exactly the matching elements."
clauses = ["range.filter.overview"]
mode = "run"
result = 42
hosted = true
*/
#include <ranges>
#include <type_traits>
int main() {
  int a[] = {3, 20, 7, 22};
  auto v = a | std::views::filter([](int i) { return i % 2 == 0; });
  int sum = 0;
  for (int i : v)
    sum += i;
  return sum;
}
