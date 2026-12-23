/* cf-test
purpose = "Mutable user formatters preserve the cv qualification of their input objects."
clauses = ["format.formattable", "format.arg"]
mode = "run"
result = 42
years = [23, 26]
hosted = true
*/
#include <format>
struct V {
  int x;
};
template <> struct std::formatter<V> {
  constexpr auto parse(std::format_parse_context &pc) { return pc.begin(); }
  auto format(V &x, std::format_context &ctx) const {
    return std::format_to(ctx.out(), "{}", x.x++);
  }
};
static_assert(std::formattable<V, char>);
static_assert(!std::formattable<const V, char>);
int main() {
  V a{41};
  auto result = std::format("{}", a);
  return result == "41" ? a.x : 1;
}
