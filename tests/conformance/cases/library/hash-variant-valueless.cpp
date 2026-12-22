/* cf-test
purpose = "Valueless variants have stable hashes and visiting one throws bad_variant_access"
clauses = ["variant.hash","variant.assign","variant.visit"]
mode = "run"
result = 42
hosted = true
*/
#include <functional>
#include <variant>
struct X {
  X() = default;
  X(X &&) { throw 1; }
  X &operator=(X &&) = default;
};
template <> struct std::hash<X> {
  std::size_t operator()(const X &) const { return 1; }
};
using V = std::variant<int, X>;
int main() {
  V a(1), b(std::in_place_index<1>);
  try {
    a = std::move(b);
  } catch (int) {
    auto h = std::hash<V>{};
    if (a.valueless_by_exception() && h(a) == h(a)) {
      try {
        std::visit([](auto &) {}, a);
      } catch (const std::bad_variant_access &) {
        return 42;
      }
    }
  }
  return 1;
}
