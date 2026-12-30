/* cf-test
purpose = "Check a function-local static constexpr object."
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
  static constexpr X x{41};
  return x.n;
}
int main() { return get() + 1; }
