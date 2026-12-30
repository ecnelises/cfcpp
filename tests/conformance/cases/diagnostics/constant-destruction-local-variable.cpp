/* cf-test
purpose = "Diagnose a runtime call in the destructor of an automatic constexpr variable."
clauses = ["dcl.constexpr", "expr.const"]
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
int get() {
  constexpr X x{41};
  return x.n;
}
int main() { return get() + 1; }
