/* cf-test
purpose = "A constexpr user specialization can delegate to a built-in formatter."
clauses = ["format.formatter.spec", "format.functions"]
mode = "run"
result = 42
years = [26]
hosted = true
*/
#include <format>
struct V {
  int x;
};
template <> struct std::formatter<V> : std::formatter<int> {
  constexpr auto format(const V &v, std::format_context &fc) const {
    return std::formatter<int>::format(v.x, fc);
  }
};
static_assert(std::format("{:03x}", V{42}) == "02a");
int main() { return 42; }
