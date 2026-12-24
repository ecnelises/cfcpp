/* cf-test
purpose = "Replace a variant alternative after resetting its optional member"
clauses = ["variant.mod", "optional.mod", "basic.life"]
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
  std::variant<int, Outer> v;
  v.emplace<Outer>();
  auto &s = std::get<1>(v);
  s.value.emplace(Active{42});
  s.value.reset();
  v.emplace<int>(42);
  return std::get<0>(v);
}
