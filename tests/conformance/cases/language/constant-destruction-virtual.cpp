/* cf-test
purpose = "Run the derived destructor before the base class's virtual destructor."
clauses = ["dcl.constexpr", "class.dtor"]
mode = "run"
result = 42
*/
void outside() {}
struct B {
  int n = 42;
  virtual constexpr ~B() {
    if (n != 42)
      outside();
  }
};
struct D : B {
  constexpr ~D() { n = 42; }
};
constexpr D d{};
int main() { return d.n; }
