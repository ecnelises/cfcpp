/* cf-test
purpose = "A custom formatter sets its own brackets and separator and delegates to a range formatter."
clauses = ["format.range.formatter"]
mode = "run"
result = 42
years = [23, 26]
hosted = true
*/
#include <format>
#include <vector>
struct List {
  std::vector<int> elements;
};
template <> struct std::formatter<List> : std::range_formatter<int> {
  constexpr formatter() {
    set_brackets("<", ">");
    set_separator("/");
  }
  auto format(const List &v, std::format_context &ctx) const {
    return std::range_formatter<int>::format(v.elements, ctx);
  }
};
int main() {
  return std::format("{:*>10:02}", List{{4, 2}}) == "***<04/02>" ? 42 : 1;
}
