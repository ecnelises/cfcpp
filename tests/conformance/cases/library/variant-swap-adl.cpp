/* cf-test
purpose = "Swapping like alternatives calls their argument-dependent swap"
clauses = ["variant.swap","variant.specalg"]
mode = "run"
result = 42
hosted = true
*/
#include <variant>
struct X {
  int v;
  friend void swap(X &a, X &b) noexcept {
    a.v = 40;
    b.v = 2;
  }
};
int main() {
  std::variant<int, X> a = X{1}, b = X{2};
  std::swap(a, b);
  return std::get<X>(a).v + std::get<X>(b).v;
}
