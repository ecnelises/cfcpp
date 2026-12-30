/* cf-test
purpose = "Reject a lifetime-extended temporary whose destructor calls a runtime function."
clauses = ["dcl.constexpr", "class.temporary"]
mode = "diagnose"
code = "E.constexpr"
*/
void outside() {}
struct X {
  int n;
  constexpr ~X() {
    if (n != 42)
      outside(); // cf-fail
  }
};
constexpr const X &x = X{41};
int main() { return 42; }
