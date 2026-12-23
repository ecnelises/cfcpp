/* cf-test
purpose = "Slicing a basic_string_view preserves its type"
clauses = ["range.take.overview","range.drop.overview"]
mode = "run"
result = 42
hosted = true
*/
#include <ranges>
#include <string_view>
int main() {
  auto v =
      std::string_view("  *abc") | std::views::drop(2) | std::views::take(1);
  static_assert(std::same_as<decltype(v), std::string_view>);
  return v.front();
}
