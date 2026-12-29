/* cf-test
purpose = "Use a block alias in a generic lambda."
clauses = ["dcl.fct"]
mode = "run"
result = 42
*/
int main() {
  using V = void;
  return []<class T = int>(V) { return T(42); }();
}
