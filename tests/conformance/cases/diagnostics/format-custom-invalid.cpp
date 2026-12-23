/* cf-test
purpose = "Reject an invalid user-defined format specifier during immediate construction."
clauses = ["format.fmt.string", "format.parse.ctx"]
mode = "diagnose"
code = "E.constexpr"
years = [23, 26]
*/
#include <format>
struct V {};
template <> struct std::formatter<V> {
  constexpr auto parse(std::format_parse_context &pc) {
    auto it = pc.begin();
    if (it != pc.end() && *it != '}')
      throw std::format_error("unexpected");
    return it;
  }
  auto format(V, std::format_context &fc) const { return fc.out(); }
};
int main() { std::format("{:x}", V{}); } // cf-fail
