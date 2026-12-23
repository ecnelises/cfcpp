/* cf-test
purpose = "Keep const and volatile members distinct during definition matching"
clauses = ["class.mfct","dcl.type.cv","dcl.fct"]
mode = "run"
result = 42
*/
struct S {
  int f() volatile;
  int f() const;
};
int S::f() volatile { return 20; }
int S::f() const { return 22; }
int main() {
  volatile S a{};
  const S b{};
  return a.f() + b.f();
}
