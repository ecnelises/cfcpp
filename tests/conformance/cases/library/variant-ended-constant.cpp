/* cf-test
purpose = "Discard inactive union storage while switching alternatives in constant evaluation"
clauses = ["variant.mod", "optional.mod", "expr.const"]
mode = "run"
result = 42
*/
#include <optional>
#include <variant>
struct X {
  int a;
  constexpr ~X() {}
};
constexpr int f() {
  std::variant<int, std::optional<X>> v;
  auto &x = v.emplace<1>();
  x.emplace(X{42});
  x.reset();
  v.emplace<int>(42);
  return std::get<0>(v);
}
static_assert(f() == 42);
int main() { return f(); }
