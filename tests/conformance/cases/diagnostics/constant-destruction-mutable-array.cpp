/* cf-test
purpose = "Check a mutable array subobject."
clauses = ["expr.const", "dcl.constexpr"]
mode = "diagnose"
code = "E.constexpr"
*/
void outside() {}
struct X {
  mutable int a[2];
  constexpr ~X() {
    if (a[1] != 2) // cf-fail
      outside();
  }
};
constexpr X x{{1, 2}};
int main() { return 42; }
