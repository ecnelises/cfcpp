/* cf-test
purpose = "Permit a constexpr destructor whose runtime-only branch is not taken."
clauses = ["dcl.constexpr", "expr.const"]
mode = "run"
result = 42
*/
void outside() {}
struct X {
  int n;
  constexpr ~X() {
    if (n != 42)
      outside();
  }
};
constexpr X x{42};
int main() { return x.n; }
