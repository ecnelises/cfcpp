/* cf-test
purpose = "A partial specialization can inherit the matching character type formatter."
clauses = ["format.functions", "format.formatter.spec"]
mode = "run"
result = 42
hosted = true
*/
#include <format>
struct V {
  int n;
};
template <class C> struct std::formatter<V, C> : std::formatter<int, C> {
  template <class Context>
  constexpr auto format(const V &v, Context &ctx) const {
    return std::formatter<int, C>::format(v.n, ctx);
  }
};
int main() { return std::format(L"{:+06}", V{42}) == L"+00042" ? 42 : 1; }
