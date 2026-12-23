/* cf-test
purpose = "Select the volatile rvalue reference member for a temporary"
clauses = ["class.mfct","dcl.type.cv","over.match.funcs"]
mode = "run"
result = 42
*/
struct S {
  int f() volatile && { return 42; }
  int f() volatile & { return 0; }
};
int main() { return S{}.f(); }
