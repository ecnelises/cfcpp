/* cf-test
purpose = "Invoke a noexcept lvalue-qualified volatile member through its pointer"
clauses = ["class.mfct","dcl.type.cv","dcl.mptr","expr.mptr.oper"]
mode = "run"
result = 42
*/
struct S {
  int x;
  int f() volatile & noexcept { return x; }
};
int main() {
  int (S::*p)() volatile & noexcept = &S::f;
  volatile S s{42};
  return (s.*p)();
}
