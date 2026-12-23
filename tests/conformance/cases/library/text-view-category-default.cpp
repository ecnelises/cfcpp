/* cf-test
purpose = "A missing comparison category in the traits selects weak ordering."
clauses = ["string.view.comparison"]
mode = "run"
result = 42
hosted = true
*/
#include <string_view>
struct T {
  using char_type = char;
  static constexpr int compare(const char *a, const char *b, std::size_t n) {
    return n ? *a - *b : 0;
  }
};
using S = std::basic_string_view<char, T>;
static_assert(std::is_same_v<decltype(S{} <=> S{}), std::weak_ordering>);
int main() { return S("a", 1) < S("b", 1) ? 42 : 0; }
