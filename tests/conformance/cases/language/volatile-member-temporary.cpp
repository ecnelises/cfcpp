/* cf-test
purpose = "Bind a prvalue to a volatile member without a ref-qualifier"
clauses = ["class.mfct","dcl.type.cv","over.match.funcs"]
mode = "run"
result = 42
*/
struct S {
  int f() volatile { return 42; }
};
int main() { return S{}.f(); }
