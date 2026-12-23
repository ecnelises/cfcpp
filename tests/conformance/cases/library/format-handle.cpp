/* cf-test
purpose = "A handle can format another user-defined argument into the same context."
clauses = ["format.arg", "format.context"]
mode = "run"
result = 42
hosted = true
*/
#include <format>
struct Point {
  int x;
};
template <> struct std::formatter<Point> {
  constexpr auto parse(std::format_parse_context &p) { return p.begin(); }
  auto format(const Point &v, std::format_context &f) const {
    return std::format_to(f.out(), "P[{}]", v.x);
  }
};
struct Proxy {};
template <> struct std::formatter<Proxy> {
  constexpr auto parse(std::format_parse_context &p) { return p.begin(); }
  auto format(Proxy, std::format_context &f) const {
    using Arg = std::basic_format_arg<std::format_context>;
    std::format_parse_context spec("}");
    std::visit_format_arg(
        [&](auto v) {
          if constexpr (std::is_same_v<decltype(v), Arg::handle>)
            v.format(spec, f);
        },
        f.arg(1));
    return f.out();
  }
};
int main() {
  return std::format("{0}", Proxy{}, Point{42}) == "P[42]" ? 42 : 1;
}
