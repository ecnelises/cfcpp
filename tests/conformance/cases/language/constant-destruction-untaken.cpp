/* cf-test
purpose = "Do not evaluate an unselected branch that assigns a mutable field."
clauses = ["expr.const", "dcl.constexpr"]
mode = "run"
result = 42
*/
struct X {
  mutable int n;
  int k;
  constexpr ~X() {
    if (k == 3)
      n = 1;
  }
};
constexpr X x{11, 42};
int main() { return x.k; }
