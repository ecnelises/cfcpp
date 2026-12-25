/* cf-test
purpose = "When every element matches, the prefix reaches the physical end and the suffix is empty."
clauses = ["range.take.while.overview", "range.drop.while.overview"]
mode = "run"
result = 42
hosted = true
*/
#include <ranges>
int main() {
  int a[]{10, 12, 20};
  auto all = [](int) { return true; };
  auto prefix = a | std::views::take_while(all);
  auto rest = a | std::views::drop_while(all);
  int sum = 0;
  for (int n : prefix) sum += n;
  return rest.begin() == rest.end() ? sum : 0;
}
