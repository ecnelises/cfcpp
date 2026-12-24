/* cf-test
purpose = "Clear a nested optional within the initially active alternative"
clauses = ["variant.ctor", "variant.mod", "optional.mod"]
mode = "run"
result = 42
*/
#include <memory>
#include <optional>
#include <variant>
struct Active {
  int x;
  constexpr ~Active() {}
};
struct Outer {
  std::optional<Active> value;
  int extra = 42;
};
int main() {
  std::variant<Outer, int> v;
  auto &s = std::get<0>(v);
  s.value.emplace(Active{42});
  s.value.reset();
  v.emplace<int>(42);
  return std::get<1>(v);
}
