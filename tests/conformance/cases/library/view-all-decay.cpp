/* cf-test
purpose = "Copy an existing view without nesting a reference adaptor"
clauses = ["range.all"]
mode = "run"
result = 42
hosted = true
*/
#include <ranges>
namespace r = std::ranges;
#include <string_view>
static_assert(
    std::same_as<std::views::all_t<std::string_view &>, std::string_view>);
int main() {
  auto v = std::views::all(std::string_view("ab"));
  return v.size() + 40;
}
