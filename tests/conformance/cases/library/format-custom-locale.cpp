/* cf-test
purpose = "The formatting context retains the caller locale for recursive output."
clauses = ["format.context", "format.functions"]
mode = "run"
result = 42
hosted = true
*/
#include <format>
struct X {
  int n;
};
template <> struct std::formatter<X> {
  constexpr auto parse(std::format_parse_context &pc) { return pc.begin(); }
  auto format(const X &v, std::format_context &fc) const {
    return std::format_to(fc.out(), fc.locale(), "{:L}", v.n);
  }
};
struct Punct : std::numpunct<char> {
  std::string do_grouping() const override { return "\3"; }
  char do_thousands_sep() const override { return '_'; }
};
int main() {
  std::locale loc(std::locale::classic(), new Punct);
  return std::format(loc, "{}", X{121245}) == "121_245" ? 42 : 1;
}
