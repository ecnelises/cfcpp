/* cf-test
purpose = "Keep ownership of a temporary input container in the view."
clauses = ["range.transform.view","range.all"]
mode = "run"
result = 42
hosted = true
years = [23,26]
*/
#include <ranges>
#include <type_traits>
#include <vector>
int main() {
  auto v = std::vector<int>{1, 21} |
           std::views::transform([](int x) { return x * 2; });
  return v[1];
}
