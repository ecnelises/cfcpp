/* cf-test
purpose = "Expose a borrowed random access view yielding pointers by value."
clauses = ["text.encoding.members", "text.encoding.aliases"]
mode = "run"
result = 42
years = [26]
hosted = true
*/
#include <ranges>
#include <string_view>
#include <text_encoding>
using E = std::text_encoding;
using View = E::aliases_view;
static_assert(std::ranges::view<View>);
static_assert(std::ranges::borrowed_range<View>);
static_assert(std::ranges::random_access_range<View>);
static_assert(
    std::is_same_v<std::ranges::range_reference_t<View>, const char *>);
constexpr auto a = E(E::ASCII).aliases();
static_assert(a.size() > 1);
static_assert(std::string_view(a.front()) == "US-ASCII");
int main() {
  for (auto s : a)
    if (std::string_view(s) == "ASCII")
      return 42;
  return 1;
}
