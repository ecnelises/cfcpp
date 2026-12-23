/* cf-test
purpose = "A temporary string view borrows storage from its character array"
clauses = ["range.range","range.view","string.view"]
mode = "run"
result = 42
hosted = true
*/
#include <ranges>
#include <string_view>
static_assert(std::ranges::view<std::string_view>);
static_assert(std::ranges::borrowed_range<std::string_view>);
static_assert(std::ranges::contiguous_range<std::string_view>);
int main() {
  const char *p = std::ranges::data(std::string_view("a"));
  return *p == 'a' ? 42 : 0;
}
