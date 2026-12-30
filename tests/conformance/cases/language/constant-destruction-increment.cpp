/* cf-test
purpose = "Let a destructor read and increment a non-mutable member."
clauses = ["dcl.constexpr", "expr.const"]
mode = "run"
result = 42
*/
struct X {
  int n;
  constexpr ~X() {
    if (n == 42)
      ++n;
  }
};
constexpr X x{42};
int main() { return x.n; }
