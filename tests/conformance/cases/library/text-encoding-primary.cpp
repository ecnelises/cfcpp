/* cf-test
purpose = "Search a temporary alias view and preserve the primary name at compile time."
clauses = ["text.encoding.members", "text.encoding.aliases"]
mode = "run"
result = 42
years = [26]
hosted = true
*/
#include <algorithm>
#include <ranges>
#include <string_view>
#include <text_encoding>
using E = std::text_encoding;
static_assert(std::is_trivially_copyable_v<E>);
static_assert(std::ranges::contains(E("UTF8").aliases(),
                                    std::string_view("UTF-8")));
static_assert(E{}.aliases().empty() && E("X-TEST").aliases().empty());
static_assert(E("latin1") == E::ISOLatin1);
int main() {
  E val("cS_ISO-latin-1");
  return val == E("ISO-8859-1") &&
                 std::string_view(val.name()) == "cS_ISO-latin-1"
             ? 42
             : 1;
}
