/* cf-test
purpose = "Failed copying with a nonthrowing move alternative preserves the previous value"
clauses = ["variant.assign"]
mode = "run"
result = 42
hosted = true
*/
#include <variant>
struct X {
  int n;
  X(int i) : n(i) {}
  X(const X &) { throw 7; }
  X(X &&other) noexcept : n(other.n) {}
  X &operator=(const X &) = default;
};
int main() {
  std::variant<int, X> a = 42, b(std::in_place_type<X>, 1);
  try {
    a = b;
  } catch (int) {
    return std::get<int>(a);
  }
  return 0;
}
