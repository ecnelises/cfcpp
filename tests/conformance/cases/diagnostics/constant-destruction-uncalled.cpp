/* cf-test
purpose = "Check the definition inside a function even if control never reaches it."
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
int main() { return 42; }
