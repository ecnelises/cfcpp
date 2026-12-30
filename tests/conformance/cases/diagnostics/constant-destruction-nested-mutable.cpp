/* cf-test
purpose = "Find a mutable member in an ordinary nested subobject."
clauses = ["expr.const", "dcl.constexpr"]
mode = "diagnose"
code = "E.constexpr"
*/
void outside() {}
struct C {
  mutable int n;
};
struct X {
  C c;
  constexpr ~X() {
    if (c.n != 2) // cf-fail
      outside();
  }
};
constexpr X x{{2}};
int main() { return 42; }
