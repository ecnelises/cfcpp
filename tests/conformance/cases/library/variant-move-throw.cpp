/* cf-test
purpose = "A throwing move construction during assignment leaves the destination valueless and reusable"
clauses = ["variant.assign","variant.status"]
mode = "run"
result = 42
hosted = true
*/
#include <variant>
struct X {
  int i;
  X(int n) : i(n) {}
  X(X &&other) : i(other.i) { throw 7; }
  X &operator=(X &&) = default;
};
int main() {
  std::variant<int, X> old(41), other(std::in_place_index<1>, 7);
  try {
    old = std::move(other);
  } catch (int n) {
    if (old.index() != std::variant_npos || !old.valueless_by_exception() ||
        !std::holds_alternative<X>(other))
      return 1;
    old.emplace<int>(n * 6);
    return std::get<int>(old);
  }
  return 0;
}
