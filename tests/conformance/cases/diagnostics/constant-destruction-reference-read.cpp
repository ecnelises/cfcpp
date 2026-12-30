/* cf-test
purpose = "Follow a reference member to non-constant storage."
clauses = ["expr.const", "dcl.constexpr"]
mode = "diagnose"
code = "E.constexpr"
*/
void outside() {}
int a = 42;
struct X {
  const int &r;
  constexpr ~X() {
    if (r != 42) // cf-fail
      outside();
  }
};
constexpr X x{a};
int main() { return 42; }
