/* cf-test
purpose = "A partially applied take limits a built-in array"
clauses = ["range.take.overview"]
mode = "run"
result = 42
hosted = true
*/
#include <ranges>
int main() {
  int a[]{40, 2, 3};
  auto v = a | std::views::take(2);
  return v.front() + v.back();
}
