/* cf-test
purpose = "Compose filtering, projection and a limit before binding the input."
clauses = ["range.filter.overview","range.transform.overview","range.take"]
mode = "run"
result = 42
hosted = true
*/
#include <ranges>
#include <type_traits>
int main() {
  int a[] = {1, 10, 3, 11, 30};
  auto op = std::views::filter([](int x) { return x > 5; }) |
            std::views::transform([](int x) { return x * 2; }) |
            std::views::take(2);
  int sum = 0;
  for (int n : a | op)
    sum += n;
  return sum;
}
