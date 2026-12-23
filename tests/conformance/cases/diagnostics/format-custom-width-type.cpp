/* cf-test
purpose = "A checked dynamic width cannot name a string argument."
clauses = ["format.parse.ctx", "format.fmt.string"]
mode = "diagnose"
code = "E.constexpr"
years = [26]
*/
#include <format>
struct V {
  int x;
};
template <> struct std::formatter<V> {
  std::size_t width = 0;
  constexpr auto parse(std::format_parse_context &pc) {
    auto p = pc.begin();
    if (p != pc.end() && *p == '{') {
      ++p;
      width = pc.next_arg_id();
      pc.check_dynamic_spec_integral(width);
      if (*p++ != '}')
        throw std::format_error("expected a nested field");
    }
    return p;
  }
  auto format(const V &v, std::format_context &ctx) const {
    int n = ctx.arg(width).visit([](auto a) {
      if constexpr (std::is_integral_v<decltype(a)>)
        return int(a);
      else
        return -1;
    });
    return std::format_to(ctx.out(), "{:0{}}", v.x, n);
  }
};
int main() {
  auto s = std::format("{:{}} / {}", V{42}, "oops", 99); // cf-fail
  return s == "0042 / 99" ? 42 : 1;
}
