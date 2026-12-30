/* cf-test
purpose = "Check mutable fields inherited from a base."
clauses = ["expr.const", "class.dtor"]
mode = "diagnose"
code = "E.constexpr"
*/
void outside() {}
struct B {
  mutable int n;
};
struct D : B {
  constexpr ~D() {
    if (n != 0) // cf-fail
      outside();
  }
};
constexpr D d{{0}};
int main() { return 42; }
