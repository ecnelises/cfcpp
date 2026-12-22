/* cf-test
purpose = "Replacement of a union alternative and typed access are constant-evaluable"
clauses = ["variant.mod","variant.get"]
mode = "constexpr"
years = [23,26]
*/
#include <variant>
constexpr int f() {
  std::variant<int, long> v;
  v.emplace<long>(42);
  return std::get<1>(v);
}
static_assert(f() == 42);
