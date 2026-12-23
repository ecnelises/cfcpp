/* cf-test
purpose = "Stream printing uses the same user specialization as formatting."
clauses = ["format.formatter.spec", "ostream.formatted.print"]
mode = "run"
result = 42
years = [23, 26]
hosted = true
*/
#include <format>

#include <print>
#include <sstream>
struct Id {
  int v;
};
template <> struct std::formatter<Id> : std::formatter<unsigned> {
  auto format(const Id &id, std::format_context &ctx) const {
    return std::formatter<unsigned>::format(id.v, ctx);
  }
};
int main() {
  std::ostringstream out;
  std::println(out, "<{:04x}>", Id{42});
  return out.str() == "<002a>\n" ? 42 : 1;
}
