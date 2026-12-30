/* cf-test
purpose = "Preserve the original image after a destructor overwrites its own member."
clauses = ["dcl.constexpr", "expr.const"]
mode = "run"
result = 42
*/
struct X {
  int n;
  constexpr ~X() { n = 3; }
};
constexpr X x{42};
int main() { return x.n; }
