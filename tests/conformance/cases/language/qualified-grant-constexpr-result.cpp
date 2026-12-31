/* cf-test
purpose = "Use the grant during constant evaluation."
clauses = ["class.conv.fct", "dcl.constexpr"]
mode = "run"
result = 42
*/
struct A {
  constexpr operator int() const;
};
class B {
  constexpr friend A::operator int() const;
  static constexpr int n = 42;
};
constexpr A::operator int() const { return B::n; }
static_assert((int)A{} == 42);
int main() { return A{}; }
