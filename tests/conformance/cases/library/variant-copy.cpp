/* cf-test
purpose = "Copy construction calls the active alternative copy constructor"
clauses = ["variant.ctor","variant.get"]
mode = "run"
result = 42
hosted = true
*/
#include <variant>
struct X {
  int n;
  X(int n) : n(n) {}
  X(const X &o) : n(o.n + 1) {}
};
int main() {
  std::variant<int, X> a(std::in_place_type<X>, 41);
  auto b = a;
  return std::get<X>(b).n;
}
