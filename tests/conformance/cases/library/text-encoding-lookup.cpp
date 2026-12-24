/* cf-test
purpose = "Normalize punctuation, case and leading zeroes while retaining the caller's spelling."
clauses = ["text.encoding.members", "text.encoding.cmp", "text.encoding.id"]
mode = "run"
result = 42
years = [26]
hosted = true
*/
#include <string_view>
#include <text_encoding>
using E = std::text_encoding;
constexpr E name("u.t.f-008");
static_assert(name.mib() == E::id::UTF8);
static_assert(E::UTF8 == name);
static_assert(E::literal() == E::UTF8);
static_assert(std::string_view(name.name()) == "u.t.f-008");
int main() {
  E ascii(E::ASCII);
  return ascii == E("US-ASCII") ? 42 : 1;
}
