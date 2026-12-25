/* cf-test
purpose = "A failed constraint throws on substitute, returns false on a probe and preserves further uses of the primary template."
clauses = ["meta.reflection.substitute", "temp.constr", "meta.reflection.exception"]
mode = "run"
result = 42
years = [26]
reference_requires = {__cpp_lib_reflection = 202603}
*/
#include <meta>
using namespace std::meta;
template<int N> requires (N == 42) struct Value { int n = N; };
consteval info check() {
  if (can_substitute(^^Value, {reflect_constant(0)})) return {};
  try {
    return substitute(^^Value, {reflect_constant(0)});
  } catch (const exception &) {
    return substitute(^^Value, {reflect_constant(42)});
  }
}
constexpr auto r = check();
static_assert(r == ^^Value<42>);
int main() { typename [:r:] n; return n.n; }
