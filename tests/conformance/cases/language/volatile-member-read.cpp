/* cf-test
purpose = "Read a field through a volatile-qualified member"
clauses = ["class.mfct","dcl.type.cv","expr.prim.this"]
mode = "run"
result = 42
*/
struct S {
  int x;
  int f() volatile { return x; }
};
int main() {
  volatile S s{42};
  return s.f();
}
