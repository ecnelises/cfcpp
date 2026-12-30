/* cf-test
purpose = "Permit a trivial explicitly defaulted constructor."
clauses = ["stmt.dcl", "class.ctor"]
mode = "run"
result = 42
*/
int main() {
  goto L;
  struct X {
    X() = default;
    int i;
  };
  X x;
L:
  x.i = 42;
  return x.i;
}
