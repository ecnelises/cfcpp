/* cf-test
purpose = "A custom traits comparison category controls the result of view comparison."
clauses = ["string.view.comparison"]
mode = "run"
result = 42
hosted = true
*/
#include <string_view>
struct Traits : std::char_traits<char> {
  using comparison_category = std::weak_ordering;
};
using S = std::basic_string_view<char, Traits>;
static_assert(std::is_same_v<decltype(S{} <=> S{}), std::weak_ordering>);
int main() { return (S("a") <=> S("b")) == std::weak_ordering::less ? 42 : 0; }
