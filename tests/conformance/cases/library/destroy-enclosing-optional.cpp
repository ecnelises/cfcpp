/* cf-test
purpose = "Reconstruct a local class after the lifetime of its optional value ends"
clauses = ["specialized.destroy", "optional.mod", "basic.life"]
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
  Outer x;
  x.value.emplace(Active{42});
  x.value.reset();
  std::destroy_at(&x);
  std::construct_at(&x);
  return x.extra;
}
