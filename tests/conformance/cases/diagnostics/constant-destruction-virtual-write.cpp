/* cf-test
purpose = "Propagate a derived destructor write to the base class's virtual destructor."
clauses = ["dcl.constexpr", "class.dtor"]
mode = "diagnose"
code = "E.constexpr"
*/
void outside() {}
struct B {
  int n = 42;
  virtual constexpr ~B() {
    if (n != 42)
      outside(); // cf-fail
  }
};
struct D : B {
  constexpr ~D() { n = 41; }
};
constexpr D d{};
int main() { return 42; }
