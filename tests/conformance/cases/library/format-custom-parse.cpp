/* cf-test
purpose = "A user formatter consumes a specifier and recursively formats its value."
clauses = ["format.formatter.spec", "format.context", "format.parse.ctx"]
mode = "run"
result = 42
hosted = true
*/
#include <format>
struct V {
  int x;
};
template <> struct std::formatter<V> {
  bool short_form = false;
  constexpr auto parse(std::format_parse_context &pc) {
    auto i = pc.begin();
    if (i != pc.end() && *i == 's') {
      short_form = true;
      ++i;
    }
    return i;
  }
  auto format(const V &v, std::format_context &fc) const {
    if (short_form)
      return std::format_to(fc.out(), "{}", v.x);
    return std::format_to(fc.out(), "V({})", v.x);
  }
};
int main() {
  V a{42};
  auto s = std::format("{} {:s}", a, V{5});
  return s == "V(42) 5" ? 42 : 1;
}
