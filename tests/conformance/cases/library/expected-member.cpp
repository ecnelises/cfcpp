/* cf-test
purpose = "Expected transform uses invocation semantics for a pointer to a member function."
clauses = ["expected.object.monadic","func.require"]
mode = "run"
result = 42
hosted = true
years = [23,26]
*/
#include <expected>
struct X {
  int n;
  int f() const { return n + 1; }
};
int main() {
  std::expected<X, int> a(X{41});
  return *a.transform(&X::f);
}
