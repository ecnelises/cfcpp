/* cf-test
purpose = "Exclude a mutable subobject when its own destructor reads a field."
clauses = ["expr.const", "class.dtor"]
mode = "diagnose"
code = "E.constexpr"
*/
void outside() {}
struct A {
  int n;
  constexpr ~A() {
    if (n == 0) // cf-fail
      outside();
  }
};
struct B {
  mutable A a;
};
constexpr B b{{42}};
int main() { return 42; }
