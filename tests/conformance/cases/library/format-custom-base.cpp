/* cf-test
purpose = "An inherited integer formatter resolves a nested width from its outer argument list."
clauses = ["format.formattable", "format.context", "format.formatter.spec"]
mode = "run"
result = 42
years = [23, 26]
hosted = true
*/
#include <format>
struct V {
  int x;
};
template <> struct std::formatter<V> : std::formatter<int> {
  auto format(const V &v, std::format_context &fc) const {
    return std::formatter<int>::format(v.x, fc);
  }
};
static_assert(std::formattable<int, char>);
static_assert(std::formattable<V, char>);
int main() { return std::format("{:0{}x}", V{42}, 5) == "0002a" ? 42 : 1; }
