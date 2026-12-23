/* cf-test
purpose = "An integral dynamic argument check permits all four promoted integer types."
clauses = ["format.arg", "format.parse.ctx"]
mode = "run"
result = 42
years = [26]
hosted = true
*/
#include <format>

struct V {};
template <> struct std::formatter<V> {
  constexpr auto parse(std::format_parse_context &p) {
    p.check_dynamic_spec_integral(1);
    p.check_dynamic_spec_string(2);
    p.check_dynamic_spec<char, bool, double>(3);
    return p.begin();
  }
  auto format(V, std::format_context &f) const { return f.out(); }
};
int main() {
  return std::format("{0}", V{}, 3u, "text", true).empty() ? 42 : 1;
}
