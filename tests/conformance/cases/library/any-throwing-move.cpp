/* cf-test
purpose = "Moving a wrapper need not invoke the target's throwing move constructor"
clauses = ["any.cons"]
mode = "run"
result = 42
hosted = true
*/
#include <any>
struct X {
  int n;
  X(int n) : n(n) {}
  X(const X &) = default;
  X(X &&) { throw 1; }
};
int main() {
  std::any a(std::in_place_type<X>, 42);
  std::any b(std::move(a));
  return std::any_cast<X &>(b).n;
}
