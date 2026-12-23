/* cf-test
purpose = "An argument store keeps a reference to the original user object."
clauses = ["format.arg.store", "format.args"]
mode = "run"
result = 42
hosted = true
*/
#include <format>
struct Cell {
  int n;
};
template <> struct std::formatter<Cell> : std::formatter<std::string_view> {
  auto format(const Cell &v, std::format_context &c) const {
    return std::formatter<std::string_view>::format(v.n == 1 ? "one" : "none",
                                                    c);
  }
};
int main() {
  Cell c{1};
  auto data = std::make_format_args(c);
  if (std::vformat("{:>5}", data) != "  one")
    return 1;
  c.n = 0;
  return std::vformat("{:>5}", data) == " none" ? 42 : 2;
}
