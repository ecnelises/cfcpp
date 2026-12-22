/* cf-test
purpose = "Throwing emplacement propagates the exception and permits recovery"
clauses = ["variant.mod"]
mode = "run"
result = 42
hosted = true
*/
#include <variant>
struct X {
  int n;
  X(int i) : n(i) { throw 7; }
};
int main() {
  std::variant<long, X> v(42L);
  try {
    v.emplace<X>(1);
  } catch (int) {
    if (v.valueless_by_exception()) {
      v.emplace<long>(42L);
    }
    return std::get<0>(v);
  }
  return 0;
}
