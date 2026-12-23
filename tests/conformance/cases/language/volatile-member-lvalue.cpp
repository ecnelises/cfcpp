/* cf-test
purpose = "Permit a mutable lvalue to call a const volatile lvalue-qualified function"
clauses = ["class.mfct","dcl.type.cv","over.match.funcs"]
mode = "run"
result = 42
*/
struct S {
  int x;
  int f() const volatile & { return x; }
};
int main() {
  S s{42};
  return s.f();
}
