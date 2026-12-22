/* cf-test
purpose = "The wrapper can move when the in-place target has a deleted move constructor"
clauses = ["any.cons"]
mode = "run"
result = 42
hosted = true
*/
#include <any>
struct X {
  int n;
  X(int i) : n(i) {}
  X(const X &) = default;
  X(X &&) = delete;
};
int main() {
  std::any a(std::in_place_type<X>, 42);
  std::any b = std::move(a);
  return std::any_cast<const X &>(b).n;
}
