/* cf-test
purpose = "Permit a valid destructor on a thread-local constexpr object."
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
thread_local constexpr X x{42};
int main() { return x.n; }
