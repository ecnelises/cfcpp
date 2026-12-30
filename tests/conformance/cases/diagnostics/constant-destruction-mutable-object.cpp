/* cf-test
purpose = "Exclude the members of a mutable class subobject."
clauses = ["expr.const", "dcl.constexpr"]
mode = "diagnose"
code = "E.constexpr"
*/
void outside() {}
struct C {
  int n;
};
struct X {
  mutable C c;
  constexpr ~X() {
    if (c.n != 2) // cf-fail
      outside();
  }
};
constexpr X x{{2}};
int main() { return 42; }
