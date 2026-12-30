/* cf-test
purpose = "A subobject without a usable comparison deletes the enclosing defaulted comparison."
clauses = ["class.spaceship", "class.compare.default"]
mode = "diagnose"
code = "E.overload.deleted"
*/
#include <compare>
struct A {
  int n;
};
struct X {
  A a;
  auto operator<=>(const X &) const = default;
};
int main() { return X{} < X{} ? 1 : 42; } // cf-fail
